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
static int entries(void){
 int n=0;for(U i=0;i<count;i++)if(kind[i]==(U)tab)n++;return n;
}
static int current(void){
 int n=0;for(U i=0;i<count;i++)if(kind[i]==(U)tab&&n++==row)return i;
 return 0;
}
static const char *title5(int i){return live[i];}
static const char *id5(void){return ids[current()];}
#include "menu30.h"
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
  home30=1;page30=section30=0;memset(ready30,0,sizeof ready30);memset(like,0,sizeof like);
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
 sourceWidth30=sourceHeight30=0;http12=0;int r=provider6(ee);
 trace29("Video width",sourceWidth30);trace29("Video height",sourceHeight30);note[0]=0;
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
static void pageLoad30(int sec,int pg){
 if(!sec){refresh29();return;}
 if(pg<1||pg>9999)return;
 char dest[128];num(add(num(add(dest,"/desktop/1.2.2/?page=getItems&type="),sec),"&genre=0&sorting=3&pagination="),pg);
 busy29=1;status5("Carregando página...");
 int rc=request5(dest,0);busy29=0;note[0]=0;
 if(rc){errnet(rc);return;}
 char *q=response;int n=0;
 while(n<30&&(q=find5(q,"onclick=\"openItem("))){
 char *title=find5(q,"<h3 class=\"title\">");if(!title||!digits(q))continue;
 saveArt30(n,q,title);num(ids[n],digits(q));copy5(live[n],title,88,'<');kind[n++]=sec-1;q=title;
 }
 if(!n){add(note,"Fim da lista ou página indisponível.");return;}
 count=n;section30=sec;tab=sec-1;home30=0;row=0;page30=pg;
 memset(ready30,0,sizeof ready30);memset(like,0,sizeof like);
 trace29("Catalog page",pg);trace29("Entries",n);
}
static int input29(U a){
 note[0]=0;
 if(a&0x2000){if(detail){detail=select9=0;return 0;}if(!home30){refresh29();return 0;}return 1;}
 if(!detail){
 if(!count){if(a&0x9000)refresh29();}
 else if(a&0x300)pageLoad30((section30+(a&256?2:1))%3,1);
 else if(a&0x1000)open5();
 else if(!home30&&(a&0x3c000)){
 int delta=a&0x10000?-10:a&0x20000?10:a&0x8000?-1:1;
 pageLoad30(section30,page30+delta<1?1:page30+delta);
 }
 else if(a&0x8000)refresh29();
 else if(a&0x4000)like[current()]^=1;
 else if(a&15){
 if(home30&&(a&3)){tab=tab?0:1;if(!entries())tab=1-tab;row=row%5;}
 else{
 int j=row+(a&1?-5:a&2?5:a&4?-1:1);
 if(j>=0&&j<entries())row=j;
 else if(!home30)pageLoad30(section30,page30+(j<0?-1:1));
 else if(j>=entries())pageLoad30(tab+1,1);
 }
 if(row>=entries())row=0;
 }
 }else if(a&0x300){
 const U modes[]={360,480,720,1080};int i=0;while(i<3&&modes[i]!=quality30)i++;
 quality30=modes[(i+(a&256?3:1))%4];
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

#ifdef CINE_API_CHECK
 probeApi29();
#endif
#ifdef CINE_STREAM_CHECK
 pageLoad30(1,500);pageLoad30(2,100);refresh29();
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
   if(!detail&&(idle<60?idle%5==0:idle%12==0)&&fetchArt30()){display5();}
   else flip();
   if(idle==55){
    int decoded=0;for(int j=0;j<60;j++)if(ready30[j]>0)decoded++;
    trace29("Posters",decoded);capture28();
   }
#ifndef TEST_TRANSPORT
   if(++idle==60)log6("27 60 quadros enviados\r\n");
#else
   (void)idle;
#endif
   continue;
  }
  if(input29(a))break;
  if(idle>=60)idle=61;
  prev=keys();display5();
 }
}
