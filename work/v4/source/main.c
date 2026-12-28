#ifdef PREVIEW
#include "font_8x16.h"
#else
#include <stdlib.h>
#include <console/console.h>
#include <input/input.h>
#include <usb/usbmain.h>
#include <xenon_soc/xenon_power.h>
#include <xenos/xenos.h>
extern const unsigned char fontdata_8x16[];
#endif
#define R 0xfd5d5d
#define W 0xffffff
enum {D=0xbabac6};
static const unsigned sky[]={0x51418a,0x216c79,0xb45138,0x305192,0x26546b,0x793457,0x39316b,0xa94431};
static unsigned frame[352][640];
#include "icons.h"
static void icon(int x,int y,int id){
 for(int i=0;i<400;i++){unsigned c=icons[id][i];if((c>>24)>100)frame[y+i/20][x+i%20]=c&0xffffff;}
}
static int t,p,page,s,e,fav[64];
static void rect(int x,int y,int w,int h,unsigned c){
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)frame[j][i]=c;
}
static void text(int x,int y,int z,unsigned c,const char *str){
 while(*str){int a=*str++;
 for(int j=0;j<16;j++)for(int i=0;i<8;i++)
 if(fontdata_8x16[a*16+j]&(128>>i))rect(x+i*z,y+j*z,z,z,c);
 x+=8*z;}
}
static void art(int x,int y,int w,int h,int k){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 int dx=i-w*(4+k%4)/9,dy=j-h/3,r=h/4;
 unsigned c=dx*dx+dy*dy<r*r?(k%2?0xffdb86:0xff8d75):sky[k];
 if((i*79+j*113)%911==0)c=W;
 for(int b=0;b<3;b++){
 int a=(i+37*k+b*73)%(2*h);if(a>h)a=2*h-a;
 if(j>h*(4+b*2)/10+a/3)c=b==0?0x372e4a:b==1?0x211e34:0x111120;}
 frame[y+j][x+i]=c;}
}
#ifndef PREVIEW
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <libfat/fat.h>
#include <ppc/cache.h>
#include <ppc/timebase.h>
#include <xenon_sound/sound.h>
#define PL_MPEG_IMPLEMENTATION
#include "pl_mpeg.h"
int bdev_enum(int,const char **);
static unsigned width,height;
static void flush_screen(void){
 volatile unsigned *ai=(volatile unsigned *)0xec806100U;
 memdcbst((void *)(ai[4]|0x80000000U),((ai[13]+31)&~31U)*((ai[14]+31)&~31U)*4);
}
static unsigned char pixels[720*576*3];
static void video(plm_t *m,plm_frame_t *f,void *u){
 (void)m;(void)u;
 unsigned w=f->width,h=f->height;
 if(!w||!h||w>720||h>576)return;
 plm_frame_to_rgb(f,pixels,w*3);
 unsigned dw=width,dh=height;
 if(w*height>h*width)dh=width*h/w;else dw=height*w/h;
 for(unsigned y=0;y<dh;y++){
 unsigned row=(y*h/dh)*w;
 for(unsigned x=0;x<dw;x++){
 unsigned char *rgb=pixels+3*(row+x*w/dw);
 console_pset(x+(width-dw)/2,y+(height-dh)/2,rgb[0],rgb[1],rgb[2]);
 }}
 flush_screen();
}
static void audio(plm_t *m,plm_samples_t *a,void *u){
 (void)m;(void)u;
 unsigned char pcm[PLM_AUDIO_SAMPLES_PER_FRAME*4];
 if(a->count>PLM_AUDIO_SAMPLES_PER_FRAME)return;
 for(unsigned i=0;i<a->count*2;i++){
 float v=a->interleaved[i];int n=v>1?32767:v< -1?-32767:(int)(v*32767);
 pcm[2*i]=n;pcm[2*i+1]=n>>8;
 }
 if(xenon_sound_get_unplayed()<32768)xenon_sound_submit(pcm,a->count*4);
}
static void pcm_out(short *p,unsigned n,unsigned ch){
 static unsigned char out[8192];
 for(unsigned i=0;i<n;i++)for(unsigned j=0;j<2;j++){
 unsigned v=(unsigned short)p[i*ch+(ch==1?0:j)];
 out[4*i+2*j]=v;out[4*i+2*j+1]=v>>8;
 }
 if(xenon_sound_get_unplayed()<32768)xenon_sound_submit(out,n*4);
}
#include "avplayer.h"
#include "stream.h"
static int play(const char *name){
 const char *dev;char path[128];int handle=-1;FILE *fp=NULL;
 for(int i=0;i<16&&!fp;i++){
 handle=bdev_enum(handle,&dev);if(handle<0)break;
 snprintf(path,sizeof path,"%s:/CINE360/%s",dev,name);fp=fopen(path,"rb");
 }
 if(!fp)return strstr(name,".TXT")?3:1;
 if(strstr(name,".TXT"))return stream(fp);
 if(strstr(name,".mp4")||strstr(name,".m3u8"))return local_av(fp,path,strstr(name,".m3u8")!=NULL);
 return run_movie(plm_create_with_file(fp,1));
}
static int run_movie(plm_t *m){
 if(!m)return 2;
 if(!plm_has_headers(m)||plm_get_width(m)<=0||plm_get_width(m)>720||plm_get_height(m)>576||
 (plm_get_num_audio_streams(m)&&plm_get_samplerate(m)!=48000)){plm_destroy(m);return 2;}
 plm_set_video_decode_callback(m,video,NULL);
 plm_set_audio_decode_callback(m,audio,NULL);plm_set_audio_lead_time(m,0.06);
 console_clrscr();uint64_t last=mftb();
 while(!plm_has_ended(m)){
 if(online){pump();if(failed)break;}
 usb_do_poll();struct controller_data_s pad={0};
 if(get_controller_data(&pad,0)&&pad.b)break;
 uint64_t now=mftb();unsigned elapsed=tb_diff_usec(now,last);
 if(elapsed>=4000){last=now;plm_decode(m,(elapsed>100000?100000:elapsed)*0.000001);}
 }
 plm_destroy(m);return 0;
}
#endif
#include "list.h"
static int error;
static const char *msg[]={"","Arquivo USB ausente","Use MPEG-1 com MP2 a 48 kHz","Confira o arquivo .TXT","Sem DHCP. Confira cabo e reinicie.","Sem resposta TCP","HTTP ou video incompativel","Cancelado","Use AVC Baseline, ate 720x576","HTTPS indisponivel","Lista ou tamanho incompativel"};
static char file[48];
static char *append(char *d,const char *p){while(*p)*d++=*p++;*d=0;return d;}
static char *number(char *d,int v){if(v>=10)d=number(d,v/10);*d++='0'+v%10;*d=0;return d;}
static int indexNow(void){return (t?total[0]:0)+p;}
static void filename(void){
 int k=indexNow();char *d=append(file,items[k].id);
 if(t){const Season *q=&items[k].list[s];d=number(append(d,"-"),q->num);d=number(append(d,"-"),q->ep[e]);}
 append(d,".mpg");
}
static void line(int x,int y,int size,unsigned color,const char *v,int limit){
 char b[64];int i=0;while(v[i]&&i<limit){b[i]=v[i];i++;}b[i]=0;
 if(v[i]){b[i-1]='.';b[i-2]='.';}text(x,y,size,color,b);
}
unsigned *draw(void){
 int k=indexNow(),start=p/4*4;char buf[64];
 rect(0,0,640,352,0x111113);
 text(18,9,2,R,"CINE360");
 icon(177,15,0);icon(264,15,1);if(fav[k])icon(277,145,2);text(203,18,1,t?D:W,"FILMES");text(290,18,1,t?W:D,"SERIES");
 rect(t?290:203,37,48,2,R);
 text(445,18,1,D,"PT-BR    /    0.4");
 art(375,54,245,126,k%8);
 const char *title=items[k].name;int len=0;while(title[len])len++;
 line(20,60,len>21?1:2,W,title,43);
 text(20,105,1,R,items[k].year);
 number(append(number(buf,p+1)," / "),total[t]);text(100,105,1,D,buf);
 text(20,148,1,D,fav[k]?"X  Remover dos favoritos":"X  Adicionar aos favoritos");
 if(!page){
 if(error)text(20,174,1,R,msg[error]);
 for(int i=0;i<4&&start+i<total[t];i++){int x=20+i*153,j=k-p+start+i;
 if(start+i==p)rect(x-3,196,147,103,R);
 art(x,199,141,71,j%8);rect(x,270,141,26,0x23232a);
 line(x+7,275,1,W,items[j].name,14);if(fav[j])text(x+123,275,1,R,"*");}
 text(20,319,1,D,"LB/RB  Categoria   A  Abrir   LT  MP4   RT  HLS   BACK  HTTP   Y  Sair");
 }else{
 if(t){
 const Season *q=&items[k].list[s];
 number(append(number(append(buf,"Temporada "),q->num),"   /   Episodio "),q->ep[e]);
 text(20,195,1,W,buf);
 for(int i=0;i<10&&e/10*10+i<q->len;i++){
 int j=e/10*10+i;number(buf,q->ep[j]);rect(20+i*56,219,50,27,j==e?R:0x292932);text(34+i*56,224,1,W,buf);}
 }
 filename();text(20,258,1,W,"USB  /  CINE360  /");text(184,258,1,D,file);
 text(20,282,1,R,error?msg[error]:"A  MPG    LT  MP4    RT  HLS    BACK  HTTP (.TXT)");
 text(20,319,1,D,t?"Cima/Baixo  Temporada    < >  Episodio    B  Voltar":"B  Voltar");
 }
 return &frame[0][0];
}
int key(int a){
 int d=a==1||a==3?-1:1;
 if(a)error=0;
 if(a==11||a==12){
#ifndef PREVIEW
 if(page){filename();char *ext=strrchr(file,46);if(ext)strcpy(ext,a==11?".mp4":".m3u8");error=play(file);}else error=play(a==11?"Teste.mp4":"Teste.m3u8");
#endif
 return 0;}
 if(a==9||a==10){
#ifndef PREVIEW
 if(a==10&&page){filename();char *ext=strrchr(file,46);if(ext)strcpy(ext,".TXT");error=play(file);return 0;}
 error=play(a==9?"Teste.mpg":"STREAM.TXT");
#endif
 page=0;return 0;}
 if(a==8)fav[indexNow()]^=1;
 if(a==6)page=0;
 if(!page){
 if(a==7||a==3||a==4){t^=1;p=0;}
 if(a==1||a==2)p=(p+d+total[t])%total[t];
 if(a==5){page=1;s=e=0;}
 }else if(a==5){
 filename();
#ifndef PREVIEW
 error=play(file);
#else
 error=1;
#endif
 }else if(t){
 int n=items[indexNow()].seasons;
 if(a==3||a==4){s=(s+d+n)%n;e=0;}
 n=items[indexNow()].list[s].len;
 if(a==1||a==2)e=(e+d+n)%n;
 }
 return indexNow()*10000+page*1000+s*100+e;
}
#ifndef PREVIEW
int main(void){
 xenos_init(VIDEO_MODE_AUTO);console_init();xenon_make_it_faster(XENON_SPEED_FULL);
 usb_init();usb_do_poll();fatInitDefault();xenon_sound_init();console_clrscr();
 unsigned w,h;console_get_dimensions(&w,&h);w*=8;h*=16;width=w;height=h;
 int prev=0,dirty=1;
 for(;;){
 usb_do_poll();struct controller_data_s pad={0};
 if(get_controller_data(&pad,0)){
 if(pad.y||pad.logo)exit(0);
 int a=pad.left?1:pad.right?2:pad.up?3:pad.down?4:pad.a?5:pad.b?6:(pad.lb||pad.rb)?7:pad.x?8:pad.start?9:pad.back?10:pad.lt>150?11:pad.rt>150?12:0;
 if(a&&a!=prev){key(a);dirty=1;}prev=a;}
 if(dirty){draw();for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
 unsigned c=frame[y*352/h][x*640/w];console_pset(x,y,c>>16,c>>8,c);}
 flush_screen();dirty=0;}
 }
}
#endif




