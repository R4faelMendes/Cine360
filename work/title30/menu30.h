#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STBI_NO_SIMD
#define STBI_NO_LINEAR
#define STBI_NO_HDR
#define STBI_NO_THREAD_LOCALS
#define STBI_MAX_DIMENSIONS 768
#define STB_IMAGE_IMPLEMENTATION
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"
#include "stb_image.h"
#pragma clang diagnostic pop
#include "type30.h"
#define LIME 0x69fcbe
#define WHITE 0xf2faf6
#define SOFT 0xa5b7ab
static U mix30(U a,U b,U x){
 U y=256-x;
 return ((((a&0xff00ff)*y+(b&0xff00ff)*x)>>8)&0xff00ff)|((((a&0xff00)*y+(b&0xff00)*x)>>8)&0xff00);
}
static int inside30(int i,int j,int w,int h,int r){
 int dx=i<r?r-i:i>=w-r?i-w+r+1:0,dy=j<r?r-j:j>=h-r?j-h+r+1:0;
 return dx*dx+dy*dy<=r*r;
}
static void box30(int x,int y,int w,int h,int r,U c){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++)if(inside30(i,j,w,h,r))frame[y+j][x+i]=c;
}
static const char *txt30(int x,int y,int size,U col,const char *s,int width){
 int end=x+width;
 while(*s){
 const char *next=s;unsigned ch=(unsigned char)*next++;
 if(ch==195&&(*next&192)==128)ch=64+(unsigned char)*next++;
 else if(ch<32||ch>126){while((*next&192)==128)next++;ch=32;}
 ch-=32;int adv=(widths30[ch]*size+18)/36;
 if(x+adv>end)break;
 for(int j=0;j<52*size/36&&y+j<720;j++){
 int sy=(j*36+18)/size;if(sy>=52)break;
 for(int i=0;i<48*size/36&&x+i<1280;i++){
 int sx=(i*36+18)/size;if(sx>=48)break;
 int k=(ch*52+sy)*48+sx;
 U a=(alpha30[k/2]>>(k%2?0:4))&15;
 if(a)frame[y+j][x+i]=mix30(frame[y+j][x+i],col,a*17);
 }}
 s=next;x+=adv;
 }
 return s;
}
static void clock30(int x,U ms){
 U sec=ms/1000;char s[24];char *p=num(s,sec/3600);
 for(int m=60;m>=1;m/=60){*p++=':';*p++='0'+sec/m%60/10;*p++='0'+sec/m%10;}
 *p=0;txt30(x,622,18,WHITE,s,115);
}
static void bar30(void){
 if(!total30)return;
 box30(50,611,1180,81,15,0x100f0b);clock30(76,current30);clock30(1104,total30);
 char res[36];num(add(num(res,sourceWidth30)," x "),sourceHeight30);txt30(915,622,16,LIME,res,165);
 txt30(430,622,18,WHITE,paused?"Pausado     A  Continuar      B  Sair":"A  Pausar       <  10 s  >       B  Sair",600);
 int n=(int)((uint64_t)(current30>total30?total30:current30)*1120/total30);
 box30(80,663,1120,6,2,0x475046);box30(80,663,n,6,0,LIME);box30(72+n,658,16,16,8,LIME);
}
static int page30,home30=1,section30,ready30[60];
static U poster30[60][150][216];
static int item30(int t,int n){
 for(unsigned i=0;i<count;i++)if(kind[i]==(unsigned)t&&n--==0)return i;
 return -1;
}
static int indexCard30(int line,int col){
 int first=home30?(line==tab?row/5*5:0):row/10*10+line*5;
 return item30(home30?line:tab,first+col);
}
static int fetchArt30(void){
 if(detail||!count||busy29)return 0;
 for(int k=-1;k<10;k++){
 int q=k<0?current():indexCard30(k/5,k%5);
 if(q<0||ready30[q]||!art30[q][0])continue;
 ready30[q]=-1;char url[160];add(add(url,"https://image.tmdb.org/t/p/w342"),art30[q]);
 int rc=load6(url,2);range_mode=0;
 if(rc||len6>600000)return 1;
 int w,h,n;unsigned char *b=stbi_load_from_memory(block6,len6,&w,&h,&n,3);
 if(!b)return 1;
 for(int j=0;j<150;j++)for(int i=0;i<216;i++){
 int crop=w*150/216;
 if(crop>h)crop=h;
 int sy=(h-crop)/4+j*crop/150;
 int sx=i*w/216;
 unsigned char *p=b+3*(sy*w+sx);
 U c=p[0]|p[1]<<8|p[2]<<16;
 poster30[q][j][i]=mix30(c,0x040905,j<65?0:(j-65)*3);
 }
 free(b);ready30[q]=1;return 1;
 }
 return 0;
}
static void card30(int x,int y,int q,int sel){
 if(q<0)return;
 if(sel)box30(x-5,y-5,226,160,12,LIME);
 box30(x,y,216,150,8,0x202e24);
 if(ready30[q]>0){
 for(int j=0;j<150;j++)for(int i=0;i<216;i++)if(inside30(i,j,216,150,8))frame[y+j][x+i]=poster30[q][j][i];
 }else txt30(x+14,y+14,14,SOFT,ready30[q]<0?"CINE360":"•  •  •",170);
 if(like[q])box30(x+185,y+12,16,16,8,LIME);
 const char *t=title5(q);
 int yy=strlen(t)>18?94:116;
 if(yy==94){
 const char *space=NULL;int width=0;
 for(const char *s=t;*s;){
 const char *at=s;unsigned c=(unsigned char)*s++;
 if(c==195&&(*s&192)==128)c=64+(unsigned char)*s++;
 if(c<32)c=32;
 width+=(widths30[c-32]*17+18)/36;
 if(c==32)space=at;
 if(width>190&&space){
 char tmp[90];memcpy(tmp,t,space-t);tmp[space-t]=0;
 txt30(x+11,y+yy,17,WHITE,tmp,194);txt30(x+11,y+yy+22,16,WHITE,space+1,194);return;
 }
 }
 }
 const char *rest=txt30(x+11,y+yy,17,WHITE,t,194);
 if(*rest&&yy<110)txt30(x+11,y+yy+22,16,WHITE,rest,194);
}
static void display5(void){
 for(int y=0;y<720;y++)for(int x=0;x<1280;x++)frame[y][x]=mix30(0x090d0b,0x18261b,(1280-x)*(720-y)/3600);
 box30(64,36,36,36,9,LIME);txt30(73,39,22,0x09210f,"C",26);
 txt30(110,39,22,WHITE,"CINE360",210);txt30(1102,42,15,SOFT,"X B O X   3 6 0",120);
 const char *tabs[]={"Início","Filmes","Séries"};
 for(int t=0;t<3;t++){
 int x=482+t*108,sel=section30==t;
 if(sel)box30(x,33,94,42,8,LIME);
 txt30(x+18,41,19,sel?0x122114:SOFT,tabs[t],85);
 }
 char b[120];
 if(!count){
 txt30(64,210,40,WHITE,busy29?"Abrindo MegaFlix":"Catálogo indisponível",1050);
 txt30(64,291,21,SOFT,"Confira a internet e o relógio do Xbox. Y atualiza a lista.",1100);
 }else if(!detail){
 txt30(64,104,14,LIME,"B I B L I O T E C A    D E    V Í D E O",800);
 txt30(62,128,47,WHITE,home30?"Sua próxima sessão":tabs[section30],1070);
 for(int l=0;l<2;l++){
 int y=246+l*211;
 if(home30){
 txt30(64,y-43,24,WHITE,tabs[l+1],400);
 txt30(1050,y-39,16,LIME,l?"LB   Ver séries  >":"RB   Ver filmes  >",180);
 }else if(!l){
 num(add(b,"Página  "),page30);txt30(64,201,20,LIME,b,330);
 txt30(769,201,16,SOFT,"X  Próxima     Y  Anterior     LT / RT  10 páginas",450);
 }
 for(int i=0;i<5;i++){int q=indexCard30(l,i);card30(64+234*i,y,q,q==current());}
 }
 }else{
 int q=current();card30(68,156,q,0);
 txt30(330,116,14,LIME,sn?"S É R I E":"F I L M E",800);
 const char *t=txt30(328,145,32,WHITE,title5(q),870);if(*t)txt30(328,185,24,WHITE,t,870);
 t=summary;for(int j=0;j<4&&*t;j++)t=txt30(330,228+26*j,18,SOFT,t,850);
 if(sn){num(add(num(add(b,"Temporada  "),seasons[ss]),"       Episódio  "),en?epnum[ee]:0);txt30(330,353,21,WHITE,b,820);
 if(en)txt30(330,389,18,SOFT,episodes[ee],850);}
 add(add(b,"Fonte PT-BR     "),provider29(select9));txt30(330,435,20,LIME,b,800);
 add(num(add(b,"Qualidade preferida     "),quality30),quality30==1080?"p experimental":"p");txt30(330,470,18,WHITE,b,800);
 box30(330,526,217,49,10,LIME);txt30(350,536,20,0x102311,sn&&!en?"A  Tentar de novo":"A  Assistir online",200);
 txt30(570,539,16,SOFT,"Y  Fonte      X  Automático      LB/RB  Qualidade",620);
 }
 if(*note)txt30(64,614,17,LIME,note,1150);
 else if(count&&!detail)txt30(64,614,17,WHITE,title5(current()),1100);
 box30(64,651,1152,1,0,0x354337);
 txt30(64,661,16,SOFT,detail?(sn?"Cima / baixo  Temporada       Esquerda / direita  Episódio       B  Voltar":"B  Voltar"):(home30?"LB / RB   Categoria       A   Detalhes       X   Favoritar       Y   Atualizar       B   Sair":"LB / RB   Categoria       A   Detalhes       X / Y   Página       B   Início"),1010);
 if(!detail&&count){num(add(num(b,(page30?page30-1:0)*30+row+1),"   /   "),(page30?page30-1:0)*30+entries());txt30(1060,661,16,SOFT,b,160);}
 flip();
}
