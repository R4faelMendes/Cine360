#include <stdio.h>
#include <stdlib.h>
#include "demo.h"
extern int start_display(void);
extern void draw_display(U*,U,U),close_display(void);
extern U XamInputGetState(U,U,void*);
extern void *ExAllocatePool(U);
extern void ExFreePool(void*);
void *malloc(size_t n){if(n>32*1024*1024)return NULL;U *b=ExAllocatePool(n+16);if(!b)return NULL;b[0]=n;return b+4;}
void free(void *p){if(p)ExFreePool((U*)p-4);}
void *calloc(size_t n,size_t k){if(k&&n>0x7fffffff/k)return NULL;void *p=malloc(n*k);if(p)memset(p,0,n*k);return p;}
void *realloc(void *p,size_t n){void *q=malloc(n);if(!q)return NULL;if(p){U size=((U*)p)[-4];memcpy(q,p,size<n?size:n);free(p);}return q;}
extern int XAudioRegisterRenderDriverClient(void*,void**),XAudioUnregisterRenderDriverClient(void*),XAudioSubmitRenderDriverFrame(void*,const float*);
static volatile U played,queued,paused;
static short stereo[32768][2];
static float planes[1536] __attribute__((aligned(128)));
static void *volatile handle;
static void tick(void *ctx){(void)ctx;
 void *h=handle;if(!h)return;
 U at=played,top=queued;
 for(U j=0;j<256;j++){
 int sound=!paused&&at!=top;
 planes[j]=sound?stereo[at&32767][0]/32768.0f:0;
 planes[256+j]=sound?stereo[at&32767][1]/32768.0f:0;
 if(sound)at++;
 }
 if(XAudioSubmitRenderDriverFrame(h,planes)>=0)played=at;
}
static struct {void (*callback)(void*);void *ctx;} cb={tick,0};
static void pcm_out(short *pcm,unsigned n,unsigned ch){
 if(!handle)return;
 U q=queued;if(q-played+n>32768)return;
 for(U i=0;i<n;i++){stereo[q&32767][0]=pcm[i*ch];stereo[q&32767][1]=pcm[i*ch+ch-1];q++;}
 __asm__ volatile("sync":::"memory");queued=q;
}
static U keys(void){struct {U id;W buttons;unsigned char state[26];} k={0};
 return XamInputGetState(0,0,&k)?0:k.buttons|(k.state[0]>160?0x10000:0)|(k.state[1]>160?0x20000:0);
}
static unsigned long long now(void){unsigned long long t;KeQuerySystemTime(&t);return t/10;}
static U *canvas,sw,sh;
static U frame[360][640];
static void flip(void){
 for(U j=0;j<sh;j++){U *src=frame[j*360/sh],*dst=canvas+j*sw;
 for(U x=0;x<sw;x++)dst[x]=src[x*640/sw];}
 draw_display(canvas,sw,sh);
}
static U clamp8(int v){return v<0?0:v>255?255:v;}
static unsigned long long nextframe;
static U previous;
static int present(unsigned char *pic,U w,U h,U delay){
 if(delay<10000||delay>200000)delay=40000;
 U dw=640,dh=360;if(w*360>640*h)dh=640*h/w;else dw=360*w/h;
 if(!dh||!dw)return 1;
 for(U j=0;j<dh;j++){
 U y=j*h/dh;U *row=frame[j+(360-dh)/2]+(640-dw)/2;
 for(U i=0;i<dw;i++){
 U x=i*w/dw,c=w*h+(y/2)*(w/2)+x/2;
 int l=(pic[y*w+x]-16)*298+128,u=pic[c]-128,v=pic[c+w*h/4]-128;
 row[i]=clamp8((l+409*v)>>8)|(clamp8((l-100*u-208*v)>>8)<<8)|(clamp8((l+516*u)>>8)<<16);
 }}
 do{U k=keys(),edge=k&~previous;previous=k;
 if(k&0x2000)return 1;
 if(edge&0x1010){paused=!paused;nextframe=now();}
 if(!paused&&now()>=nextframe)break;
 pause_ms(paused?15:1);
 }while(1);
 if(now()>nextframe+300000)nextframe=now();
 flip();nextframe+=delay;return 0;
}
#include "files.h"
extern int NtClose(U),NtQueryInformationFile(U,U*,void*,U,U),NtReadFile(U,U,U,U,U*,void*,U,int64_t*);
static int file_read_impl(FILE *f,int64_t off,void *dst,size_t n){
 U io[2]={0};return NtReadFile((U)f,0,0,0,io,dst,n,&off)!=0||io[1]!=n;
}
#include "avplayer.h"
static int play_media(Media *m){
 played=queued=paused=0;previous=keys();
 void *h=0;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);nextframe=now();
 int r=mp4_video(m);
 if(handle){if(!r)for(int i=0;i<20&&played!=queued;i++)pause_ms(5);
 handle=0;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 return r==7?0:r;
}
static int local_movie(const char *name){
 U f=CreateFileA(name,0x80000000,1,NULL,3,128,0);
 if(!f||f==0xffffffff)return 1;
 U io[2]={0};unsigned long long info[4]={0};
 int r=8;if(!NtQueryInformationFile(f,io,info,24,5)&&info[1]>0&&info[1]<0x80000000ULL){
 Media m={(FILE*)f,0,(size_t)info[1]};r=play_media(&m);}
 NtClose(f);return r;
}

