#include "type32.h"
#define LIME 0x69fcbe
#define WHITE 0xf2faf6
#define SOFT 0xa5b7ab
static U mix30(U a,U b,U x){
 U y=256-x;
 return ((((a&0xff00ff)*y+(b&0xff00ff)*x)>>8)&0xff00ff)|((((a&0xff00)*y+(b&0xff00)*x)>>8)&0xff00);
}
static int scale31(int i){return paint31<0?i/2:paint31?i*3/2:i;}
static U *pixels31(int y){return paint31<0?canvas33[y]:paint31?full30[y]:frame[y];}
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
 if(!totalView33)return;
 box30(50,611,1180,81,15,0x100f0b);clock30(76,stamp33);clock30(1104,totalView33);
 char res[36];char *tail=num(add(num(res,width33)," x "),height33);add(tail,"  /  60 Hz");txt30(915,622,16,LIME,res,182);
 txt30(430,622,18,WHITE,paused?"Pausado     A  Continuar      B  Sair":"A  Pausar       <  10 s  >       B  Sair",600);
 int n=(int)((uint64_t)(stamp33>totalView33?totalView33:stamp33)*1120/totalView33);
 box30(80,663,1120,6,2,0x475046);box30(80,663,n,6,0,LIME);box30(72+n,658,16,16,8,LIME);
}
static int indexCard30(int line,int col){
 int first=home30?(line==tab?row/COLUMNS35*COLUMNS35:0):row/(2*COLUMNS35)*(2*COLUMNS35)+line*COLUMNS35;
 return item30(home30?line:tab,first+col);
}
#include "covers31.h"
#include "catalog31.h"
#include "hints40.h"
static const char *caption39(int x,int y,int size,const char *s,int width){
 const char *first=s,*space=NULL;
 int end=scale31(x+width),pos=scale31(x);
 const Glyph32 *font=font32(scale31(size));
 while(*s){
  const char *next=s;unsigned ch=(unsigned char)*next++;
  if(ch==195&&(*next&192)==128)ch=64+(unsigned char)*next++;
  else if(ch<32||ch>126){while((*next&192)==128)next++;ch=32;}
  if(ch==32)space=s;
  if(pos+font[ch-32].adv>end)break;
  pos+=font[ch-32].adv;s=next;
 }
 if(*s&&space&&space>first)s=space;
 char line[128];unsigned n=(unsigned)(s-first);if(n>=sizeof line)n=sizeof line-1;
 memcpy(line,first,n);line[n]=0;txt30(x,y,size,WHITE,line,width);
 while(*s==' ')s++;return s;
}
static void poster35(int x,int y,int q,int sel,int big){
 if(q<0)return;
 int w=big?282:126,h=big?422:188;
 if(sel)box30(x-4,y-4,w+8,h+8,11,LIME);
 int slot=coverSlot31(art30[q]);
 int large=big&&*largeKey35&&!strcmp(largeKey35,art30[q]);
 if(large||(slot>=0&&covers31[slot].valid)){
  Cover31 *c=covers31+(slot>=0?slot:0);if(slot>=0)c->use=++stamp31;
  int X=scale31(x),Y=scale31(y),width=scale31(w),height=scale31(h);
  int map[424];if(big)for(int i=0;i<width;i++)map[i]=i*CARD_W31/width;
  for(int j=0;j<height;j++){
   int pad=0;
   if(j<12||j>=height-12)while(!inside30(pad,j,width,height,12))pad++;
   U *out=&full30[Y+j][X],*in=c->image+(j*CARD_H31/height)*CARD_W31;
   if(large)memcpy(out+pad,detailArt35+j*ART_W35+pad,(ART_W35-2*pad)*sizeof(U));
   else if(!big)memcpy(out+pad,in+pad,(CARD_W31-2*pad)*sizeof(U));
   else for(int i=pad;i<width-pad;i++)out[i]=in[map[i]];
  }
  if(doc39[q]){
   const char *s=title5(q);int step=big?37:18,pad=big?20:9;
   char part39[32];const char *suffix=strstr(s," - ");
   if(!big&&suffix&&prefix6(s,"Previdência: ")&&suffix[3]>='1'&&suffix[3]<='3'){
    num(add(part39,"Previdência   Episódio "),suffix[3]-'0');s=part39;
   }
   for(int i=0;*s&&i<(big?4:3);i++)s=caption39(x+pad,y+(big?218:98)+i*step,big?24:14,s,w-pad*2);
   txt30(x+pad,y+h-(big?49:26),big?19:12,LIME,minas39(doc39[q]->media)?"TV Assembleia":"TV Câmara",w-pad*2);
  }
 }else{
  box30(x,y,w,h,8,0x202e24);
  txt30(x+10,y+10,12,SOFT,"CINE360",104);
  const char *text=title5(q);
  for(int i=0;*text&&i<4;i++)text=txt30(x+10,y+h/2-18+i*20,15,WHITE,text,w-20);
 }
 if(inLater40(digits(ids[q]))>=0)mark40(x+w-30,y+6);
 const Play37 *p=latest37(q);
 if(!big&&p){
  int done=completed37(p);
  int z=y+h-27;
  box30(x+4,z,w-8,23,5,0x101712);
  char label[48];add(label,done?"Assistido":"Continuar");
  if(kind[q])num(add(num(add(label,"T"),p->season),"  E"),p->episode);
  txt30(x+12,z+2,13,done?WHITE:LIME,label,w-18);
  U progress=p->total?(U)((uint64_t)p->at*(w-16)/p->total):0;
  box30(x+8,z+20,w-16,3,0,0x465147);
  if(progress)box30(x+8,z+20,done?w-16:(int)progress,3,0,LIME);
 }
}
// Wrap the synopsis on word boundaries using the same font as the menu.
static const char *wrap35(int y,const char *p){
 int end=scale31(823),x=0;const char *s=p,*space=NULL;
 const Glyph32 *font=font32(scale31(17));
 while(*s){
  if(*s==' ')space=s;
  U c=(unsigned char)*s++;
  if(c==195&&(*s&192)==128)c=64+(unsigned char)*s++;
  else if(c<32||c>126){while((*s&192)==128)s++;c=32;}
  x+=font[c-32].adv;
  if(x>end){
   if(!space||space==p)return txt30(385,y,17,SOFT,p,823);
   char text[sizeof summary];memcpy(text,p,space-p);text[space-p]=0;
   txt30(385,y,17,SOFT,text,823);return space+1;
  }
 }
 txt30(385,y,17,SOFT,p,823);return s;
}
static void detail35(int q){
 char b[140];
 poster35(64,121,q,0,1);
 txt30(385,100,14,LIME,sn?"S É R I E":doc39[q]?"D O C U M E N T Á R I O":"F I L M E",440);
 const char *t=txt30(383,123,32,WHITE,title5(q),831);
 int y=173;
 if(*t){txt30(384,165,22,WHITE,t,825);y=202;}
 t=summary;
 for(int j=0;j<(sn?(y>180?1:2):7)&&*t;j++)t=wrap35(y+j*24,t);
 if(sn){
  txt30(385,240,17,WHITE,"Temporadas",163);
  int first=ss>3?ss-3:0;
  if(first+9>(int)sn)first=sn>9?(int)sn-9:0;
  for(int j=0;j<9&&first+j<(int)sn;j++){
   int x=547+j*74,on=first+j==ss;
   box30(x,234,63,37,8,on?LIME:0x223026);
   num(b,seasons[first+j]);txt30(x+(strlen(b)>1?19:25),241,17,on?0x102311:WHITE,b,44);
  }
  num(add(num(add(b,"Temporada "),seasons[ss]),"    /    "),en);
  add(b+strlen(b),en==1?" episódio":" episódios");
  txt30(385,290,16,SOFT,b,551);
  if(en){
   num(add(num(b,ee+1),"  /  "),en);txt30(1110,290,16,SOFT,b,106);
   int top=ee>1?ee-1:0;if(top+4>(int)en)top=en>4?(int)en-4:0;
   for(int i=0;i<4&&i+top<(int)en;i++){
    int e=i+top,yy=322+i*50,on=e==ee;
    box30(384,yy,832,44,8,on?0x2c4232:0x1d291f);
    if(on)box30(384,yy+6,4,32,2,LIME);
    num(add(b,epnum[e]<10?"E0":"E"),epnum[e]);
    txt30(404,yy+10,17,on?LIME:SOFT,b,68);
    const Play37 *seen=episode37(e);
    txt30(475,yy+9,18,on?WHITE:SOFT,episodes[e],seen?430:562);
    if(seen)txt30(920,yy+11,14,LIME,completed37(seen)?"Assistido":"Em curso",116);
    txt30(1052,yy+11,15,on?LIME:SOFT,!playable35(e)?"Sem fonte":hdDetail41?"Conferir":(doc39[q]||hasBR35(e))?"PT-BR":"Dublado",140);
   }
  }else txt30(385,349,19,WHITE,"Sem episódios disponíveis",620);
 }else{
  txt30(385,411,17,SOFT,doc39[q]?"Produção brasileira   /   Acervo de documentários":"Qualidade automática até 1080p",650);
 }
 txt30(64,560,14,SOFT,"FONTE",88);
 if(playable35(ee))add(b,hdDetail41?"RedeCanais HD":doc39[q]?(minas39(doc39[q]->media)?"TV Assembleia  /  PT-BR":"TV Câmara  /  PT-BR"):"Automática  /  PT-BR");
 else add(b,"Sem fonte disponível");
 txt30(64,580,17,WHITE,b,305);
 int saved40=inLater40(digits(ids[q]))>=0;
 box30(619,547,235,50,10,saved40?0x274a38:0x22362b);
 glyph40(632,561,"X",0xffbe72);
 txt30(666,561,16,saved40?LIME:WHITE,saved40?"Remover da lista":"Assistir mais tarde",182);
 const Play37 *play=episode37(ee);
 U resume=resumePoint37(play);
 box30(384,547,217,50,10,LIME);
 if(resume){
  char *end=num(add(b,"A   Retomar   "),resume/60000);add(end," min");
  txt30(397,560,16,0x102311,b,197);
  txt30(873,561,16,SOFT,"Y   Ver do início",270);
 }else txt30(403,559,18,0x102311,!playable35(ee)?"A   Tentar de novo":completed37(play)?"A   Ver de novo":"A   Assistir online",192);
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
 footer40();
}
static void loading40(void){
 // The menu still owns the CPU canvas here. Dim the detail view once.
 for(U y=0;y<1080;y++)for(U x=0;x<1920;x++){
  U c=full30[y][x];full30[y][x]=((c&0xfcfcfc)>>2)+0x050905;
 }
 box30(504,284,272,161,24,0x101c15);
 U phase=(U)(now()/3500)&255;
 for(int y=-54;y<=54;y++)for(int x=-54;x<=54;x++){
  if(x*x+y*y<=54*54)full30[540+y][960+x]=wheelPixel40(x,y,54,phase);
 }
 txt30(578,401,18,WHITE,"Carregando...",176);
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
 header40();
 const char *tabs[]={"Início","Filmes","Séries","Busca","Histórico","Assistir mais tarde"};
 if(panel32){
  drawPanel32();paint31=0;draw_display(&full30[0][0],1920,1080);return;
 }
 char b[120];
 if(!count){
 txt30(64,210,40,WHITE,busy29?"Abrindo MegaFlix":"Catálogo indisponível",1050);
 txt30(64,291,21,SOFT,"Confira a internet e o relógio do Xbox. START atualiza a lista.",1100);
 }else if(!detail){
 int remaining=remaining33();
 const char *heading=sort31==HD41?"RedeCanais HD":sort31==NEW40?"Adições recentes":sort31==DOCS39?"Documentários BR":section30==4?"Meu histórico":home30?"Sua próxima sessão":section30==3?title32:sort31>=10?genres32[type32(sort31)].name:tabs[section30];
 txt30(62,84,31,WHITE,heading,852);
 txt30(961,83,16,WHITE,sort31==HD41?"Busca por dublagem":"Áudio em português",260);
 if(remaining&&worker31&&entries()<row+16)add(b,"Conferindo fontes...");
 else if(genrePage33)add(b,"Atualizando categoria...");
 else add(num(b,home30?sizes33[0]+sizes33[1]:sizes33[tab])," títulos");
 txt30(961,107,14,SOFT,b,255);
 for(int l=0;l<2;l++){
  int y=178+l*236;
  if(home30){
   txt30(64,y-35,21,WHITE,tabs[l+1],400);
   txt30(1050,y-31,15,LIME,l?"RB  2x   Ver séries  >":"RB   Ver filmes  >",180);
  }else if(!l){
   txt30(64,143,17,LIME,sort31==HD41?"START   Mais filmes      Y   Mais séries":section30==LATER40?"Salvos neste Xbox   /   LS para remover":section30==4?"Vistos recentemente neste Xbox":section30==3?"Resultados":sort31==NEW40?"Novos filmes, documentários e séries":sort31==DOCS39?"TV Câmara e TV Assembleia MG":"Filmes e séries em português",390);
   txt30(934,144,15,SOFT,section30==LATER40?"X na ficha para editar":(entries()&&inLater40(digits(id5()))>=0?"Pressione LS para remover":"Pressione LS para salvar"),281);
  }
  if(indexCard30(l,0)<0&&(home30||!l))
   txt30(66,y+56,20,SOFT,section30==LATER40?"Abra um título e aperte X para assistir mais tarde.":section30==4?"Os filmes e as séries que você assistir vão aparecer aqui.":genrePage33&&!length33[tab]?"Carregando títulos...":remaining&&worker31?"Conferindo disponibilidade...":"Sem vídeo confirmado aqui.",1135);
  for(int i=0;i<COLUMNS35;i++){int q=indexCard30(l,i);poster35(65+146*i,y,q,q==current(),0);}
 }
 }else detail35(current());
 if(*note)txt30(64,614,17,LIME,note,1150);
 else if(detail)txt30(64,614,15,SOFT,"Use o analógico esquerdo ou o direcional para navegar.",820);
 else if(entries()&&!detail){
  const Play37 *p=latest37(current());
  txt30(64,614,17,WHITE,title5(current()),815);
  if(!p)txt30(906,614,15,SOFT,sort31==HD41?"Conferir dublagem ao abrir":doc39[current()]?(minas39(doc39[current()]->media)?"TV Assembleia  /  PT-BR":"TV Câmara  /  PT-BR"):visible32(current())?"Áudio BR indicado":lookup38[current()]?"Conferir áudio ao reproduzir":"Consultar disponibilidade",305);
  if(p){
   if(completed37(p))add(b,"Assistido");
   else num(add(num(add(b,"Visto até  "),p->at/60000),"  /  "),p->total/60000);
   if(!completed37(p))add(b+strlen(b)," min");
   txt30(932,614,16,LIME,b,284);
  }
 }
 footer40();
 if(opening40)loading40();
 paint31=0;draw_display(&full30[0][0],1920,1080);
}
