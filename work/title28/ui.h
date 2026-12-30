#include "icons.h"
#include "font_8x16.h"
#include "list.h"
#define WHITE5 0xf8f7f7
#define SOFT5 0xc6bbb4
#define GREEN5 0x84e62c
#define BG5 0x191512
#define MUTED5 0x989291
static int saved8[3],column8[3];
static int tab,row,detail,online,ss,ee,like[106],err5;
static char note[128],name5[100];
static int request5(char *endpoint,int posting){
 add(host6,SERVER);post=posting;range_mode=0;add(path,endpoint);int r=check();post=0;return r;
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
 if(!online)return total[tab];
 int n=0;for(U i=0;i<count;i++)if(kind[i]==(U)tab)n++;return n;
}
static int current(void){
 if(!online)return row+(tab?24:0);
 int n=0;for(U i=0;i<count;i++)if(kind[i]==(U)tab&&n++==row)return i;
 return 0;
}
static const char *title5(int i){return online?live[i]:items[i].name;}
static const char *id5(void){return online?ids[current()]:items[current()].id;}
static int liked(int k){return k+(online?46:0);}
static void filename5(void){
 char *p=add(add(name5,"game:\\Videos\\"),id5());
 if(sn&&en)p=num(add(num(add(p,"-"),seasons[ss]),"-"),epnum[ee]);add(p,".mp4");
}
static void display5(void){
 rect5(0,0,640,360,BG5);rect5(0,0,640,52,0x241f19);
 text5(22,10,2,WHITE5,"CINE",4);text5(86,10,2,GREEN5,"360",3);
 int numtabs=online?3:2;
 for(int i=0;i<numtabs;i++){
 int x=169+i*116;if(i<2)icon5(x,17,i);
 text5(x+25,19,1,tab==i?GREEN5:SOFT5,i==0?"Filmes":i==1?"Séries":"Em alta",9);
 if(tab==i)rect5(x,48,88,3,GREEN5);
 }
 text5(545,19,1,online?GREEN5:MUTED5,online?"ONLINE":"LOCAL",8);
 int n=entries(),k=current();char b[64];
 if(!detail){
 int start=row/9*9;
 for(int j=0;start+j<n&&j<9;j++){
 int saved=row;row=start+j;int q=current();row=saved;
 int x=20+j%3*202,y=62+j/3*68,sel=row==start+j;
 rect5(x,y,195,62,sel?0x42382d:0x28221d);
 rect5(x,y,195,3,sel?GREEN5:0x383028);
 const char *p=text5(x+9,y+12,1,sel?WHITE5:SOFT5,title5(q),21);
 text5(x+9,y+31,1,sel?WHITE5:SOFT5,p,19);if(like[liked(q)])icon5(x+169,y+35,2);
 }
 if(n){num(add(num(b,row+1)," / "),n);text5(22,271,1,GREEN5,b,12);text5(130,271,1,WHITE5,title5(k),60);}else text5(22,271,1,SOFT5,"Sem títulos nesta seção",42);
 }else{
 text5(22,66,strlen(title5(k))<36?2:1,WHITE5,title5(k),73);
 wrap5(22,109,*summary?summary:"Seleção salva. Para consultar o MegaFlix, volte e pressione Y.",72,4);
 if(sn){
 num(add(b,"Temporada "),seasons[ss]);text5(22,187,1,GREEN5,b,26);
 if(en){num(add(b,"Episódio "),epnum[ee]);text5(204,187,1,WHITE5,b,22);
 text5(22,209,1,SOFT5,episodes[ee],72);}
 else text5(204,187,1,SOFT5,"Sem episódios disponíveis",42);
 }else text5(22,187,1,GREEN5,online?"Filme":"Arquivo local",30);
 filename5();text5(22,239,1,MUTED5,name5,72);
 text5(22,270,1,WHITE5,online&&(!sn||en)?"A  Online   Y  Fontes   RS  Upbolt   X  Local   RT  Link .txt":"X  Abrir MP4 local    RT  Link .txt",70);
 }
 if(!*note&&!detail)text5(22,298,1,MUTED5,"A  Detalhes   X  Favoritar   RS  Lista direta   LT  HLS   RT  Teste",72);
 if(*note)text5(22,298,1,0x8acafa,note,74);
 rect5(0,320,640,40,0x251e19);
 text5(22,331,1,SOFT5,detail?(sn?"Cima/baixo  Temporada    Esq/dir  Episódio    B  Voltar":"B  Voltar"):"LB/RB  Seção   Y  Online   START  MP4   LS  Web   BACK  Local   B  Sair",74);
 flip();
}
static void status5(const char *s){add(note,s);display5();}
static void errnet(int r){num(add(note,"Falha ao consultar o serviço. Código "),r);}
static void geteps(void){
 ee=en=0;urls[0][0]=0;
 if(!online){
 const Season *q=&items[current()].list[ss];en=q->len;
 for(U i=0;i<en;i++){epnum[i]=q->ep[i];episodes[i][0]=0;}return;
 }
 char dest[144];add(add(num(add(dest,"/desktop/1.2.2/?page=getEpisodes&season="),seasons[ss]),"&idItem="),id5());
 int r=request5(dest,1);if(r){errnet(r);return;}parse_episodes();
}
static void message5(void){
 if(online&&!*note&&!urls[ee][0])add(note,"A  Automático   RS  Upbolt   RB  Vidnest   Y  Fontes");
}
static void open5(void){
 ss=ee=sn=en=0;urls[0][0]=summary[0]=note[0]=0;
 if(online){
 status5("Consultando detalhes...");char dest[130];add(add(dest,"/desktop/1.2.2/?page=viewItem&id="),id5());
 int r=request5(dest,0);note[0]=0;if(r){errnet(r);return;}
 details5();
 }else{sn=items[current()].seasons;for(U i=0;i<sn;i++)seasons[i]=items[current()].list[i].num;}
 if(sn)geteps();detail=1;message5();
}
#ifndef TEST_TRANSPORT
#include "direct16.h"
#endif
static void launch5(int mode){
#ifndef TEST_TRANSPORT
 if(mode==2&&!select9){
 status5("Procurando na lista direta...");
 int idx=total16?linked16():refresh16()?-1:linked16();
 if(idx>=0){
 int rc=play_url6(streams16[idx].url);
 if(!rc||keys()&0x2000){add(note,"Reprodução encerrada.");
 return;}
 }
 }
#endif
 int r;
 if(mode==0){Media m={0,demo,sizeof demo};r=play_media(&m);}
 else if(mode==1){filename5();r=local_movie(name5);}
 else if(mode==3){status5("FFmpeg: carregando teste HLS online...");r=hls6(WEBTEST,1);if(r){num(add(note,"Teste HLS falhou. Código "),r);}else add(note,"Teste HLS encerrado.");return;}
 else if(mode==4){filename5();status5("Abrindo link da pasta Videos...");r=from_text6(name5);}
 else if(mode==5){status5("Reproduzindo teste local em três segmentos...");r=sample6();}
 else{status5(select9==6?"Consultando Upbolt PT-BR...":select9==1?"Consultando Vidhigh...":select9==9?"Consultando Vidnest...":"Buscando fontes PT-BR. B cancela entre tentativas.");r=provider6(ee);
 if(select9==9&&(r==7||r==8||r==11||r==18)){
 int original=r;
 for(int n=0;n<2;n++){
 if(keys()&0x2000){r=0;break;}
 select9=n?6:8;
 status5(n?"Tentando Upbolt PT-BR...":"Vidnest indisponível. Tentando Jodwish PT-BR...");
 r=provider6(ee);if(!r)break;
 }
 select9=9;if(r)r=original;
 }
 }
 if(select9==9&&(r==7||r==8)){add(note,"Vidnest sem conexão ou falha de vídeo. Y mostra outras fontes.");return;}
 if(r==23){add(note,"Lulustream indisponível (521). RB tenta de novo. Y mostra fontes.");return;}
 if(r==18){num(add(note,"Servidor indisponível. HTTP "),http12);return;}
 add(note,r==16?"Sem provedor PT-BR compatível.":r==15?"Arquivo .txt não encontrado em Videos.":r==12?(select9==6?"Upbolt sem vídeo direto.":select9==1?"Vidhigh sem MP4/HLS direto.":select9==9?"Vidnest sem MP4/HLS direto.":"Sem vídeo direto. Y mostra as fontes PT-BR."):r==14?"Lista HLS ou segmento incompatível.":r==13?"Endereço HTTPS incompatível.":r==1?"Arquivo ausente na pasta Videos.":r==11?"Servidor sem suporte a leitura parcial do MP4.":r?"Não foi possível abrir o vídeo. Teste H.264 de 8 bits em SD.":"Reprodução encerrada.");
}
#include "browser.h"
static void ui5(void){
 U prev=0,idle27=0;display5();
#ifndef TEST_TRANSPORT
 first26();log6("26 Menu enviado\r\n");
 prev=keys();log6("26 Controle consultado\r\n");
#endif
 for(;;){
 pause_ms(16);U k=keys(),a=k&~prev;prev=k;
 if((k&0x30)==0x30)break;
 if(!a){
 flip();
 #ifndef TEST_TRANSPORT
 if(idle27<60&&++idle27==60)log6("27 60 quadros enviados\r\n");
#else
 (void)idle27;
#endif
 continue;
 }
 note[0]=0;
 if(a&0x2000){if(detail)detail=0;else break;}
 else if(!detail){
 #ifndef TEST_TRANSPORT
 if(a&128){direct16();}else
#endif
 if(a&0x8000){
 status5("Consultando catálogo por HTTPS...");int r=request5("/desktop/1.2.2/?page=home",0);
 if(!r)r=parse_titles();note[0]=0;
 if(r)errnet(r);else{row=tab=0;memset(saved8,0,sizeof saved8);memset(column8,0,sizeof column8);online=1;memset(like+46,0,60*sizeof(int));}
 }else if(a&32){online=tab=row=0;memset(saved8,0,sizeof saved8);memset(column8,0,sizeof column8);}
 else if(a&64)browser10(-1);else if(a&16)launch5(0);else if(a&0x10000)launch5(3);else if(a&0x20000)launch5(5);
 else if(a&0x300){int n=online?3:2;saved8[tab]=row;tab=(tab+(a&256?n-1:1))%n;row=saved8[tab]<entries()?saved8[tab]:0;}
 else if(entries()){
 int n=entries();if(a&15)row=grid8(row,n,a,&column8[tab]);
 else if(a&0x1000)open5();
 else if(a&0x4000)like[liked(current())]^=1;
 }
 }else{
 if(sn&&(a&3)){ss=(ss+(a&1?sn-1:1))%sn;geteps();}
 if(en&&(a&12))ee=(ee+(a&4?en-1:1))%en;
 if((a&0x8000)&&online&&(!sn||en))browser10(ee);
 else if((a&0x20000)&&(!sn||en))launch5(4);
 else if((a&0x4000)&&(!sn||en))launch5(1);
 else if((a&0x1380)&&online&&(!sn||en)){select9=a&128?6:a&256?1:a&512?9:0;launch5(2);select9=0;}
 message5();
 }
 prev=keys();display5();
 }}
