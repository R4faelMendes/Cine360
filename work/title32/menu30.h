#include "type32.h"
#define LIME 0x69fcbe
#define WHITE 0xf2faf6
#define SOFT 0xa5b7ab
static U mix30(U a,U b,U x){
 U y=256-x;
 return ((((a&0xff00ff)*y+(b&0xff00ff)*x)>>8)&0xff00ff)|((((a&0xff00)*y+(b&0xff00)*x)>>8)&0xff00);
}
static int scale31(int i){return paint31<0?i/2:paint31?i*3/2:i;}
static U *pixels31(int y){return paint31<0?light32[y]:paint31?full30[y]:frame[y];}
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
static const Glyph32 *font32(int size){
 unsigned k=0;
 while(k+1<sizeof sizes32&&sizes32[k]<size)k++;
 return glyphs32+k*224;
}
static const char *txt30(int x,int y,int size,U col,const char *s,int width){
 int end=scale31(x+width);x=scale31(x);y=scale31(y);
 const Glyph32 *font=font32(scale31(size));
 int maxY=scale31(720),maxX=scale31(1280);
 while(*s){
  const char *next=s;unsigned ch=(unsigned char)*next++;
  if(ch==195&&(*next&192)==128)ch=64+(unsigned char)*next++;
  else if(ch<32||ch>126){while((*next&192)==128)next++;ch=32;}
  const Glyph32 *g=font+ch-32;
  if(x+g->adv>end)break;
  const unsigned char *ink=ink32+g->offset;
  for(int j=0;j<g->h;j++,ink+=g->w){
   int yy=y+g->y+j;
   if(yy<0||yy>=maxY)continue;
   U *dst=pixels31(yy);
   for(int i=0;i<g->w;i++){
    U a=ink[i];int xx=x+g->x+i;
    if(a&&xx>=0&&xx<maxX)dst[xx]=a==255?col:mix30(dst[xx],col,a);
   }
  }
  s=next;x+=g->adv;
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
 char res[36];char *tail=num(add(num(res,sourceWidth30)," x "),sourceHeight30);if(low32)add(tail,"  Leve");txt30(915,622,16,LIME,res,182);
 txt30(430,622,18,WHITE,paused?"Pausado     A  Continuar      B  Sair":"A  Pausar       <  10 s  >       B  Sair",600);
 int n=(int)((uint64_t)(current30>total30?total30:current30)*1120/total30);
 box30(80,663,1120,6,2,0x475046);box30(80,663,n,6,0,LIME);box30(72+n,658,16,16,8,LIME);
}
static int page30,home30=1,section30;
static int item30(int t,int n){
 for(unsigned i=0;i<count;i++)if(visible32(i)&&kind[i]==(unsigned)t&&n--==0)return i;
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
 width+=font32(25)[c-32].adv;
 if(c==32)space=at;
 if(width>286&&space){
 char tmp[90];memcpy(tmp,t,space-t);tmp[space-t]=0;
 txt30(x+11,y+yy,17,WHITE,tmp,194);txt30(x+11,y+yy+22,16,WHITE,space+1,194);return;
 }
 }
 }
 const char *rest=txt30(x+11,y+yy,17,WHITE,t,194);
 if(*rest&&yy<110)txt30(x+11,y+yy+22,16,WHITE,rest,194);
}
static void drawPanel32(void){
 int search=panel32==1;
 txt30(62,104,32,WHITE,search?"Pesquisar":"Categorias",840);
 if(search){
  box30(64,166,1152,58,10,0x25342b);
  const char *q=*query32?query32:"Digite o nome do filme ou da série";
  txt30(86,181,21,*query32?WHITE:SOFT,q,1090);
  for(int i=0;i<36;i++){
   int x=64+i%6*194,y=244+i/6*50;
   char ch[2]={keys32[i],0};
   box30(x,y,181,42,8,key32==i?LIME:0x1e2a21);
   txt30(x+82,y+8,18,key32==i?0x091a10:WHITE,ch,55);
  }
  box30(64,554,1152,48,9,key32==36?LIME:0x293b2b);
  txt30(560,564,19,key32==36?0x091a10:LIME,"START   Buscar",240);
 }else{
  txt30(64,168,18,LIME,section32==1?"Filmes    /    LB ou RB para séries":"Séries    /    LB ou RB para filmes",740);
  for(int i=0;i<24;i++){
   int x=64+i%4*291,y=218+i/4*65;
   box30(x,y,278,54,9,key32==i?LIME:0x1e2a21);
   txt30(x+20,y+13,19,key32==i?0x091a10:WHITE,genres32[i].name,246);
  }
 }
 if(*note)txt30(64,614,17,LIME,note,1150);
 box30(64,651,1152,1,0,0x354337);
 txt30(64,661,16,SOFT,search?"A   Digitar         X   Apagar         Y   Espaço         START   Buscar         B   Voltar":"A   Escolher         LB / RB   Filmes ou séries         B   Voltar",1152);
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
 txt30(110,39,22,WHITE,"CINE360",210);if(!detail){
 box30(872,33,182,42,18,0x1e2a21);
 txt30(888,42,16,LIME,"X",24);txt30(916,42,16,SOFT,*query32?query32:"Pesquisar",125);
 txt30(1080,42,16,LIME,"Y",25);txt30(1105,42,16,WHITE,"Categorias",112);
 }
 const char *tabs[]={"Início","Filmes","Séries","Busca"};
 for(int t=0;t<3;t++){
 int x=413+t*108,sel=!panel32&&section30==t;
 if(sel)box30(x,33,94,42,8,LIME);
 txt30(x+18,41,19,sel?0x122114:SOFT,tabs[t],85);
 }
 if(panel32){
  drawPanel32();paint31=0;draw_display(&full30[0][0],1920,1080);return;
 }
 char b[120];
 if(!count){
 txt30(64,210,40,WHITE,busy29?"Abrindo MegaFlix":"Catálogo indisponível",1050);
 txt30(64,291,21,SOFT,"Confira a internet e o relógio do Xbox. START atualiza a lista.",1100);
 }else if(!detail){
 int remaining=checks32();
 txt30(64,103,14,LIME,only32?"U P B O L T    /    P T - B R":"T O D A S    A S    F O N T E S",800);
 const char *heading=home30?"Sua próxima sessão":section30==3?title32:sort31>=10?genres32[type32(sort31)].name:tabs[section30];
 txt30(62,126,47,WHITE,heading,850);
 txt30(961,150,16,WHITE,only32?"BACK   Todas as fontes":"BACK   Só Upbolt",260);
 if(only32&&remaining&&worker31){
  num(add(num(add(b,"Conferindo   "),count-remaining)," / "),count);txt30(961,175,14,SOFT,b,255);
 }
 for(int l=0;l<2;l++){
 int y=246+l*211;
 if(home30){
 txt30(64,y-43,24,WHITE,tabs[l+1],400);
 txt30(1050,y-39,16,LIME,l?"LB   Ver séries  >":"RB   Ver filmes  >",180);
 }else if(!l){
 if(section30==3)add(b,"Resultados");else num(add(b,"Página  "),page30);
 txt30(64,201,20,LIME,b,330);
 txt30(781,204,16,SOFT,section30==3?"X   Refinar pesquisa":"LT   Página anterior      RT   Próxima página",440);
 }
 if(indexCard30(l,0)<0&&(home30||!l))
  txt30(66,y+48,20,SOFT,remaining&&worker31?"Conferindo as fontes em PT-BR...":"Sem Upbolt confirmado aqui. BACK mostra todas as fontes.",1135);
 for(int i=0;i<5;i++){int q=indexCard30(l,i);card30(64+234*i,y,q,q==current());}
 }
 }else{
 int q=current();card30(68,156,q,0);
 txt30(330,116,14,LIME,sn?"S É R I E":"F I L M E",800);
 const char *t=txt30(328,145,32,WHITE,title5(q),870);if(*t)txt30(328,185,24,WHITE,t,870);
 t=summary;for(int j=0;j<4&&*t;j++)t=txt30(330,228+26*j,18,SOFT,t,850);
 if(sn){num(add(num(add(b,"Temporada  "),seasons[ss]),"       Episódio  "),en?epnum[ee]:0);txt30(330,353,21,WHITE,b,820);
 if(en)txt30(330,389,18,SOFT,episodes[ee],850);}
 add(add(b,"Fonte PT-BR     "),sn&&!en?"Sem episódios":provider29(select9));txt30(330,435,20,LIME,b,800);
 if(quality30)add(num(add(b,"Qualidade preferida     "),quality30),quality30==1080?"p   Full HD adaptável":"p");
 else add(b,"Modo fluido     0.28   /   360p");txt30(330,470,18,WHITE,b,800);
 box30(330,526,217,49,10,LIME);txt30(350,536,20,0x102311,sn&&!en?"A  Tentar de novo":"A  Assistir online",200);
 txt30(570,539,16,SOFT,only32?(quality30?"X  Fluido 0.28       LB/RB  Qualidade":"X  Full HD       LB/RB  Qualidade"):
  quality30?"X  Fluido 0.28       LB/RB  Qualidade       Y  Fonte":"X  Full HD       LB/RB  Qualidade       Y  Fonte",620);
 }
 if(*note)txt30(64,614,17,LIME,note,1150);
 else if(entries()&&!detail)txt30(64,614,17,WHITE,title5(current()),1100);
 box30(64,651,1152,1,0,0x354337);
 txt30(64,661,16,SOFT,detail?(sn?"Cima / baixo  Temporada       Esquerda / direita  Episódio       B  Voltar":"B  Voltar"):"LB / RB   Abas       LT / RT   Página       A   Detalhes       START   Atualizar       B   Voltar",1010);
 if(!detail&&count){num(add(num(b,entries()?row+1:0),"   /   "),entries());txt30(1060,661,16,SOFT,b,160);}
 paint31=0;draw_display(&full30[0][0],1920,1080);
}
