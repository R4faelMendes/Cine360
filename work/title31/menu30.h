#include "type30.h"
#define LIME 0x69fcbe
#define WHITE 0xf2faf6
#define SOFT 0xa5b7ab
static U mix30(U a,U b,U x){
 U y=256-x;
 return ((((a&0xff00ff)*y+(b&0xff00ff)*x)>>8)&0xff00ff)|((((a&0xff00)*y+(b&0xff00)*x)>>8)&0xff00);
}
static int scale31(int i){return paint31?i*3/2:i;}
static U *pixels31(int y){return paint31?full30[y]:frame[y];}
static int inside30(int i,int j,int w,int h,int r){
 int dx=i<r?r-i:i>=w-r?i-w+r+1:0,dy=j<r?r-j:j>=h-r?j-h+r+1:0;
 return dx*dx+dy*dy<=r*r;
}
static void box30(int x,int y,int w,int h,int r,U c){
 w=scale31(x+w)-scale31(x);h=scale31(y+h)-scale31(y);
 x=scale31(x);y=scale31(y);r=scale31(r);
 for(int j=0;j<h;j++){
  U *dst=pixels31(y+j)+x;
  for(int i=0;i<w;i++)if(inside30(i,j,w,h,r))dst[i]=c;
 }
}
static const char *txt30(int x,int y,int size,U col,const char *s,int width){
 int end=scale31(x+width);x=scale31(x);y=scale31(y);size=scale31(size);
 while(*s){
 const char *next=s;unsigned ch=(unsigned char)*next++;
 if(ch==195&&(*next&192)==128)ch=64+(unsigned char)*next++;
 else if(ch<32||ch>126){while((*next&192)==128)next++;ch=32;}
 ch-=32;int adv=(widths30[ch]*size+18)/36;
 if(x+adv>end)break;
 for(int j=0;j<52*size/36&&y+j<(paint31?1080:720);j++){
 int sy=(j*36+18)/size;if(sy>=52)break;
 for(int i=0;i<48*size/36&&x+i<(paint31?1920:1280);i++){
 int sx=(i*36+18)/size;if(sx>=48)break;
 int k=(ch*52+sy)*48+sx;
 U a=(alpha30[k/2]>>(k%2?0:4))&15;
 if(a)pixels31(y+j)[x+i]=mix30(pixels31(y+j)[x+i],col,a*17);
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
static int page30,home30=1,section30;
static int item30(int t,int n){
 for(unsigned i=0;i<count;i++)if(kind[i]==(unsigned)t&&n--==0)return i;
 return -1;
}
static int indexCard30(int line,int col){
 int first=home30?(line==tab?row/5*5:0):row/10*10+line*5;
 return item30(home30?line:tab,first+col);
}
#include "covers31.h"
#include "catalog31.h"
static void card30(int x,int y,int q,int sel){
 if(q<0)return;
 if(sel)box30(x-5,y-5,226,160,12,LIME);
 int slot=coverSlot31(art30[q]);
 if(slot>=0&&covers31[slot].valid){
  Cover31 *c=covers31+slot;c->use=++stamp31;
  int X=scale31(x),Y=scale31(y);
  for(int j=0;j<225;j++){
   int pad=0;
   if(j<12||j>=213)while(!inside30(pad,j,324,225,12))pad++;
   memcpy(&full30[Y+j][X+pad],c->image+j*324+pad,(324-2*pad)*sizeof(U));
  }
 }else{
  box30(x,y,216,150,8,0x202e24);
  txt30(x+14,y+14,14,SOFT,slot>=0?"CINE360":"... ",170);
 }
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
 paint31=1;
 // Color at a given row is constant in each of 120 strips.
 for(int y=0;y<1080;y++){
  for(int x=0;x<1920;x+=16){
   U c=mix30(0x090d0b,0x18261b,(1920-x)*(1080-y)/8100);
   for(int i=0;i<16;i++)full30[y][x+i]=c;
  }
 }
 box30(64,36,36,36,9,LIME);txt30(73,39,22,0x09210f,"C",26);
 txt30(110,39,22,WHITE,"CINE360",210);txt30(1091,42,15,SOFT,"X B O X   3 6 0",132);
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
 txt30(64,104,14,LIME,sort31==3?"L A N Ç A M E N T O S":"P O P U L A R E S",800);
 txt30(62,128,47,WHITE,home30?"Sua próxima sessão":tabs[section30],890);
 txt30(946,154,16,SOFT,sort31==3?"BACK   Ver populares":"BACK   Ver lançamentos",295);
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
 add(num(add(b,"Qualidade preferida     "),quality30),quality30==1080?"p   Full HD":"p");txt30(330,470,18,WHITE,b,800);
 box30(330,526,217,49,10,LIME);txt30(350,536,20,0x102311,sn&&!en?"A  Tentar de novo":"A  Assistir online",200);
 txt30(570,539,16,SOFT,"Y  Fonte      X  Automático      LB/RB  Qualidade",620);
 }
 if(*note)txt30(64,614,17,LIME,note,1150);
 else if(count&&!detail)txt30(64,614,17,WHITE,title5(current()),1100);
 box30(64,651,1152,1,0,0x354337);
 txt30(64,661,16,SOFT,detail?(sn?"Cima / baixo  Temporada       Esquerda / direita  Episódio       B  Voltar":"B  Voltar"):(home30?"LB / RB   Categoria       A   Detalhes       X   Favoritar       Y   Atualizar       START + BACK   Sair":"LB / RB   Categoria       A   Detalhes       X / Y   Página       B   Início"),1010);
 if(!detail&&count){num(add(num(b,row+1),"   /   "),entries());txt30(1060,661,16,SOFT,b,160);}
 paint31=0;draw_display(&full30[0][0],1920,1080);
}
