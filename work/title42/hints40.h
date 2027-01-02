// Button legends use the same 1080p glyph atlas as the posters.
static void glyph40(int x,int y,const char *key,U face){
 int n=(int)strlen(key),w=n==1?23:n==2?34:n==4?53:58;
 if(!strcmp(key,"LS")){
  box30(x+4,y,23,23,11,0x567061);box30(x+6,y+2,19,19,9,0x203728);
  box30(x+8,y+3,14,14,7,0x8ca693);box30(x+10,y+5,10,10,5,0x415849);
  box30(x,y+10,3,3,1,LIME);box30(x+28,y+10,3,3,1,LIME);
  return;
 }
 if(n==1){
  box30(x,y,23,23,11,face);
  txt30(x+7,y+2,14,0x0c1810,key,16);
 }else{
  box30(x,y+1,w,21,6,0x35493e);
  txt30(x+(n==2?7:6),y+2,14,WHITE,key,w-7);
 }
}
static void hint40(int x,const char *key,const char *label,U face){
 glyph40(x,661,key,face);
 int n=(int)strlen(key);
 txt30(x+(n==1?31:n==2?42:n==4?61:67),662,15,SOFT,label,205);
}
static void duo40(int x,const char *a,const char *b,const char *label){
 glyph40(x,661,a,0);glyph40(x+37,661,b,0);
 txt30(x+79,662,15,SOFT,label,141);
}
static void footer40(void){
 box30(64,648,1152,1,0,0x354337);
 if(panel32==1){
  hint40(64,"A","Digitar",LIME);hint40(252,"X","Apagar",0xffbe72);
  hint40(439,"Y","Espaço",0x63ceff);hint40(638,"START","Buscar",0);
 }else if(panel32==2){
  hint40(64,"A","Escolher",LIME);hint40(231,"X","Documentários BR",0xffbe72);
  hint40(506,"Y","Novidades",0x63ceff);hint40(674,"RS","RedeCanais HD",0);duo40(898,"LB","RB","Filmes / Séries");
 }else if(detail){
  if(sn){duo40(64,"LB","RB","Temporada");hint40(292,"LS","Episódio",0);duo40(470,"LT","RT","Pular 5");}
  hint40(sn?686:64,"X",inLater40(digits(id5()))>=0?"Remover da lista":"Assistir mais tarde",0xffbe72);
 }else{
  hint40(64,"A","Detalhes",LIME);hint40(192,"LS","Navegar",0);
  duo40(318,"LB","RB","Abas");duo40(454,"LT","RT","Pular 10");
  if(sort31==HD41){hint40(625,"START","+ Filmes",0);hint40(796,"Y","+ Séries",0x63ceff);}
  else{hint40(625,"RS",section30==LATER40?"Início":"Minha lista",0);hint40(779,"START","Atualizar",0);}
 }
 hint40(panel32||detail?1109:945,"B","Voltar",0x7c8bff);
 if(!detail&&!panel32&&count){
  char b[40];num(add(num(b,entries()?row+1:0),"  /  "),entries());txt30(1060,662,15,SOFT,b,156);
 }
}
static void mark40(int x,int y){
 // Folded bookmark, inset from the selection border.
 box30(x,y,22,28,4,0x102019);
 box30(x+5,y+4,12,13,1,LIME);
 for(int j=0;j<6;j++){
  box30(x+5,y+17+j,6-j,1,0,LIME);
  box30(x+11+j,y+17+j,6-j,1,0,LIME);
 }
}
#include "brand42.h"
// The header is always composited on the 1920 x 1080 menu surface.
// Alpha bytes keep the edges smooth without a file read or an RGBA texture.
static void drawBrand42(void){
 for(U y=0;y<sizeof brand42/sizeof brand42[0];y++){
  U *dst=full30[47+y]+96;
  for(U x=0;x<sizeof brand42[0];x++){
   U a=brand42[y][x];
   if(!a)continue;
   U ink=(x<49||x>=151)?LIME:0xf5fbf6;
   dst[x]=a==255?ink:mix30(dst[x],ink,a);
  }
 }
}
static void header40(void){
 drawBrand42();
 if(detail){
  txt30(1027,39,14,SOFT,"X B O X   3 6 0",181);return;
 }
 static const char *names[]={"Início","Filmes","Séries","Minha lista"};
 static const int x[]={258,352,446,540},w[]={81,81,81,123};
 for(int i=0;i<4;i++){
  int sel=!panel32&&sort31!=HD41&&section30==(i==3?LATER40:i);
  if(sel)box30(x[i],30,w[i],37,9,LIME);
  txt30(x[i]+(i?15:18),37,16,sel?0x0c2214:SOFT,names[i],w[i]-14);
 }
 if(section30==4&&!panel32)box30(686,30,157,37,8,0x274a38);
 glyph40(693,37,"BACK",0);txt30(754,38,15,WHITE,"Histórico",92);
 box30(866,30,172,37,18,0x203028);
 glyph40(875,37,"X",0xffbe72);txt30(907,38,15,SOFT,*query32?query32:"Pesquisar",119);
 glyph40(1081,37,"Y",0x63ceff);txt30(1113,38,15,WHITE,sort31==HD41&&!panel32?"Mais séries":"Categorias",102);
}
