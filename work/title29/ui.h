#include "icons.h"
#include "font_8x16.h"

#define WHITE5 0xf8f7f7
#define SOFT5 0xc6bbb4
#define GREEN5 0x84e62c
#define BG5 0x191512
#define MUTED5 0x989291
static int saved8[3],column8[3];
static int tab,row,detail,ss,ee,like[60],busy29;
static char note[128];
static const char *provider29(int id){
 static const char *const names[]={"Automático","Vidhigh","Lulustream","Vidara","Playmate","UPNS","Upbolt","Filemoon","Jodwish","Vidnest"};
 return id>=0&&id<=9?names[id]:"HTTPS";
}
static int request5(char *endpoint,int posting){
 add(host6,SERVER);post=posting;range_mode=0;add(path,endpoint);int r=check();post=0;
 event12(strstr(endpoint,"viewItem")?"API item":strstr(endpoint,"getEpisodes")?"API episodes":"API home",r);
 return r;
}
static void rect5(int x,int y,int w,int h,U color){
 for(int j=y;j<y+h&&j<360;j++)for(int i=x;i<x+w&&i<640;i++)if(i>=0&&j>=0)frame[j][i]=color;
}
static void icon5(int x,int y,int k){
 for(int j=0;j<400;j++){U c=icons[k][j];if(c>>24>100)frame[y+j/20][x+j%20]=((c&255)<<16)|(c&65280)|((c>>16)&255);}
}
static unsigned letter5(const char **s){
 unsigned c=(unsigned char)*(*s)++;
 if(c==195&&**s){
 unsigned a=(unsigned char)*(*s)++;
 const char *letters="AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty";
 if(a>=128&&a<=191){switch(a){
 case 161:return 160;case 169:return 130;case 170:return 136;case 167:return 135;
 case 173:return 161;case 179:return 162;case 186:return 163;case 180:return 147;
 case 137:return 144;case 135:return 128;case 163:return 256;case 181:return 257;
 default:return letters[a-128];}}
 }
 if(c>=128){while(((unsigned char)**s&192)==128)(*s)++;return ' ';}
 return c;
}
static const char *text5(int x,int y,int scale,U col,const char *s,int cap){
 for(int n=0;*s&&n<cap;n++,x+=8*scale){
 unsigned c=letter5(&s);if(c>=256){for(int i=1;i<7;i++)rect5(x+i*scale,y+scale*(i==1||i==4||i==5?4:3),scale,scale,col);c=c==256?'a':'o';}
 for(int j=0;j<16;j++){int mask=fontdata_8x16[c*16+j];for(int i=0;i<8;i++)if(mask&(128>>i))rect5(x+i*scale,y+j*scale,scale,scale,col);}
 }
 return s;
}
static const char *cardLine29(int x,int y,U color,const char *p){
 const char *scan=p;int n=0,space=0;
 while(*scan&&n<21){if(*scan==' ')space=n;letter5(&scan);n++;}
 if(*scan&&*scan!=' '&&space>0)n=space;
 p=text5(x,y,1,color,p,n);
 while(*p==' ')p++;
 return p;
}
static void wrap5(int x,int y,const char *p,int cols,int lines){
 while(lines--&&*p){
 while(*p==' ')p++;
 const char *s=p;int n=0,last=0;
 while(*s&&n<cols){if(*s==' ')last=n;letter5(&s);n++;}
 if(*s&&last>0)n=last;
 p=text5(x,y,1,SOFT5,p,n);y+=17;
 }
}
static int entries(void){
 int n=0;for(U i=0;i<count;i++)if(kind[i]==(U)tab)n++;return n;
}
static int current(void){
 int n=0;for(U i=0;i<count;i++)if(kind[i]==(U)tab&&n++==row)return i;
 return 0;
}
static const char *title5(int i){return live[i];}
static const char *id5(void){return ids[current()];}
static void display5(void){
 rect5(0,0,640,360,BG5);rect5(0,0,640,52,0x241f19);
 text5(22,10,2,WHITE5,"CINE",4);text5(86,10,2,GREEN5,"360",3);
 int numtabs=3;
 for(int i=0;i<numtabs;i++){
 int x=169+i*116;if(i<2)icon5(x,17,i);
 text5(x+25,19,1,tab==i?GREEN5:SOFT5,i==0?"Filmes":i==1?"Séries":"Em alta",9);
 if(tab==i)rect5(x,48,88,3,GREEN5);
 }
 text5(545,19,1,count?GREEN5:MUTED5,count?"ONLINE":busy29?"REDE":"SEM REDE",8);
 int n=entries(),k=current();char b[64];
 if(!detail){
 if(!count){
  text5(22,99,2,WHITE5,busy29?"Abrindo MegaFlix":"Catálogo indisponível",35);
  text5(22,152,1,SOFT5,busy29?"Carregando filmes e séries online...":"Verifique a internet e a data do Xbox. Y para tentar de novo.",72);
 }
 int start=row/9*9;
 for(int j=0;start+j<n&&j<9;j++){
 int saved=row;row=start+j;int q=current();row=saved;
 int x=20+j%3*202,y=62+j/3*68,sel=row==start+j;
 rect5(x,y,195,62,sel?0x42382d:0x28221d);
 rect5(x,y,195,3,sel?GREEN5:0x383028);
 const char *p=cardLine29(x+9,y+12,sel?WHITE5:SOFT5,title5(q));
 text5(x+9,y+31,1,sel?WHITE5:SOFT5,p,19);if(like[q])icon5(x+169,y+35,2);
 }
 if(n){num(add(num(b,row+1)," / "),n);text5(22,271,1,GREEN5,b,12);text5(130,271,1,WHITE5,title5(k),60);}else if(count)text5(22,271,1,SOFT5,"Sem títulos nesta seção",42);
 }else{
 text5(22,66,strlen(title5(k))<36?2:1,WHITE5,title5(k),73);
 wrap5(22,109,*summary?summary:"Sinopse indisponível.",72,4);
 if(sn){
 num(add(b,"Temporada "),seasons[ss]);text5(22,187,1,GREEN5,b,26);
 if(en){num(add(b,"Episódio "),epnum[ee]);text5(204,187,1,WHITE5,b,22);
 text5(22,209,1,SOFT5,episodes[ee],72);}
 else text5(204,187,1,SOFT5,"Sem episódios disponíveis",42);
 }else text5(22,187,1,GREEN5,"Filme",30);
 char source[90];add(add(source,"Fonte PT-BR   "),provider29(select9));
 text5(22,239,1,MUTED5,source,72);
 text5(22,270,1,WHITE5,sn&&!en?"A  Tentar novamente":"A  Assistir online    Y  Trocar fonte    X  Automático",73);
 }
 if(!*note&&!detail&&count)text5(22,298,1,MUTED5,"A  Detalhes   X  Favoritar   Y  Atualizar catálogo",72);
 if(*note)text5(22,298,1,0x8acafa,note,74);
 rect5(0,320,640,40,0x251e19);
 text5(22,331,1,SOFT5,detail?(sn?"Cima/baixo  Temporada    Esq/dir  Episódio    B  Voltar":"B  Voltar"):"LB/RB  Seção    Setas  Navegar    B  Sair",74);
 flip();
}
static void status5(const char *s){add(note,s);display5();}
static void errnet(int r){
 if(http12>=400){num(add(note,"Servidor respondeu HTTP "),http12);return;}
 if(r==154){add(note,"Certificado fora da validade. Confira a data e a hora do Xbox.");return;}
 if(r>=100){num(add(note,"Falha na conexão segura. TLS "),r-100);return;}
 if(r==5){add(note,"A API respondeu sem títulos. Y para atualizar.");return;}
 if(r==7)add(note,"Falha de DNS. Confira a conexão do Xbox.");
 else if(r==8)add(note,"Falha ao conectar ao servidor.");
 else if(r==6)add(note,"A rede do Xbox não iniciou.");
 else num(add(note,"Falha na consulta. Código "),r);
#ifndef TEST_TRANSPORT
 if(netError29>0)num(add(note+strlen(note)," XNet "),(U)netError29);
#endif
}
static void showSource29(int id){
 char msg[108];char *p=add(add(msg,"Abrindo "),id?provider29(id):"vídeo online");
 add(p,"...  B cancela entre tentativas.");status5(msg);
}
static int refresh29(void){
 busy29=1;
 status5("Consultando o catálogo online...");
 int r=request5("/desktop/1.2.2/?page=home",0);
 if(!r)r=parse_titles();
 busy29=0;note[0]=0;
 if(r){errnet(r);if(!count)tab=row=0;}
 else{
  tab=row=detail=select9=0;
  memset(saved8,0,sizeof saved8);memset(column8,0,sizeof column8);memset(like,0,sizeof like);
  if(!entries()){tab=1;if(!entries())tab=2;}
 }
 event12("API catalog parsed",r);
#ifndef TEST_TRANSPORT
 if(!r)trace29("Titles",(int)count);
#endif
 display5();return r;
}
static void geteps(void){
 ee=en=select9=0;urls[0][0]=0;
 char dest[144];add(add(num(add(dest,"/desktop/1.2.2/?page=getEpisodes&season="),seasons[ss]),"&idItem="),id5());
 status5("Carregando episódios...");
 int r=request5(dest,1);note[0]=0;
 if(r){errnet(r);return;}
 parse_episodes();
 if(!en)add(note,"Nenhum episódio recebido. A para tentar de novo.");
 event12("API episodes parsed",en?0:5);
}
static void open5(void){
 ss=ee=sn=en=select9=0;urls[0][0]=summary[0]=note[0]=0;
 status5("Consultando detalhes...");char dest[130];add(add(dest,"/desktop/1.2.2/?page=viewItem&id="),id5());
 int r=request5(dest,0);note[0]=0;if(r){errnet(r);return;}
 details5();detail=1;if(sn)geteps();
}
static void changeSource29(void){
 static const int priority[]={6,8,9,2,1,3,4,5,7};
 int present[10]={0},choices[10]={0},n=1,at=0;
 for(int i=0;i<MAX_BR17&&providers[ee][i][0];i++){
  int id=source17(providers[ee][i]);if(id>0&&id<10)present[id]=1;
 }
 for(unsigned i=0;i<sizeof priority/sizeof priority[0];i++){
  int id=priority[i];if(!present[id])continue;
  if(select9==id)at=n;
  choices[n++]=id;
 }
 select9=choices[(at+1)%n];
 if(n==1)add(note,"Sem outra fonte identificada para este título.");
}
static void watch29(void){
 http12=0;int r=provider6(ee);note[0]=0;
 event12("Playback end",r);
 if(!r){add(note,"Reprodução encerrada.");return;}
 if(r==18&&lastHttp29){num(add(note,"Fonte indisponível. HTTP "),lastHttp29);return;}
 if(r==8&&http12==200){add(note,"Vídeo incompatível com o player. Y para trocar a fonte.");return;}
 if(r==6||r==7||r==8||r>=100){errnet(r);return;}
 if(r==16){add(note,"Este título não tem fonte PT-BR compatível.");return;}
 if(r==23){add(note,"Lulustream indisponível. Y para trocar a fonte.");return;}
 if(r==14){add(note,"Playlist ou segmento incompatível. Y para trocar a fonte.");return;}
 if(r==11){add(note,"O servidor não aceitou leitura parcial do MP4.");return;}
 if(r==13){add(note,"Endereço de vídeo incompatível. Y para trocar a fonte.");return;}
 add(note,"Sem vídeo direto nesta fonte. Y para trocar a fonte.");
}
static int input29(U a){
 note[0]=0;
 if(a&0x2000){if(detail){detail=select9=0;return 0;}return 1;}
 if(!detail){
  if((a&0x8000)||(!count&&(a&0x1000)))refresh29();
  else if(count&&(a&0x300)){
   saved8[tab]=row;tab=(tab+(a&256?2:1))%3;
   row=saved8[tab]<entries()?saved8[tab]:0;
  }else if(entries()){
   if(a&15)row=grid8(row,entries(),a,&column8[tab]);
   else if(a&0x1000)open5();
   else if(a&0x4000)like[current()]^=1;
  }
 }else if(sn&&(a&3)){
  ss=(ss+(a&1?sn-1:1))%sn;geteps();
 }else if(en&&(a&12)){
  ee=(ee+(a&4?en-1:1))%en;select9=0;
 }else if(sn&&!en){if(a&0x1000)geteps();}
 else if(a&0x8000)changeSource29();
 else if(a&0x4000)select9=0;
 else if(a&0x1000)watch29();
 return 0;
}
#ifdef CINE_API_CHECK
#include "probe29.h"
#endif
static void ui5(void){
 busy29=1;display5();
#ifndef TEST_TRANSPORT
 first26();log6("26 Interface online pronta\r\n");
#endif
 // The first flip publishes the surface. The second also submits it to XAM.
 flip();refresh29();
#ifndef TEST_TRANSPORT
 capture28();
#ifdef CINE_API_CHECK
 probeApi29();
#endif
#ifdef CINE_STREAM_CHECK
 status5("Teste HLS por HTTPS");
 unsigned before=videoFrames29;
 int rc=hls6(WEBTEST,1);
 event12("Probe HLS",rc);
 trace29("Decoded frames",videoFrames29-before);
 trace29("Queued audio",queued);
 trace29("Submitted audio",played);
 display5();
#endif
#endif
 U prev=keys(),idle=0;
 for(;;){
  pause_ms(16);U k=keys(),a=k&~prev;prev=k;
  if((k&0x30)==0x30)break;
  if(!a){
   flip();
#ifndef TEST_TRANSPORT
   if(idle<60&&++idle==60)log6("27 60 quadros enviados\r\n");
#else
   (void)idle;
#endif
   continue;
  }
  if(input29(a))break;
  prev=keys();display5();
 }
}
