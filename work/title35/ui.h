static int tab,row,detail,ss,ee,busy29;
static char note[128];
static const char *provider29(int id){
 static const char *const names[]={"Automático","Vidhigh","Lulustream","Vidara","Playmate","UPNS","Upbolt","Filemoon","Jodwish","Vidnest","Player web"};
 return id>=0&&id<=10?names[id]:"HTTPS";
}
static int request5(char *endpoint,int posting){
 add(host6,SERVER);post=posting;range_mode=0;add(path,endpoint);int r=check();post=0;
 event12(strstr(endpoint,"viewItem")?"API item":strstr(endpoint,"getEpisodes")?"API episodes":"API home",r);
 return r;
}
#include "filter32.h"
#include "library33.h"
static const char *title5(int i){return live[i];}
static const char *id5(void){return ids[current()];}
static int explicit35;
static int hasBR35(unsigned ep){return ep<128&&(firstOriginal35[ep]||urls[ep][0]);}
static int playable35(unsigned ep){return (!sn||ep<en)&&(hasBR35(ep)||(!only32&&hasOriginal35(ep)));}
static void prefer35(void){
 original35=!only32&&!hasBR35(ee)&&hasOriginal35(ee);explicit35=0;
 select9=up32(ee)?6:0;
 if(original35)for(int i=firstOriginal35[ee];i<MAX_BR17&&providers[ee][i][0];i++)
  if(source17(providers[ee][i])==6)select9=6;
}
#include "menu30.h"
static void status5(const char *s){add(note,s);display5();}
static void errnet(int r){
 if(http12>=400){num(add(note,"Servidor respondeu HTTP "),http12);return;}
 if(r==154){add(note,"Certificado fora da validade. Confira a data e a hora do Xbox.");return;}
 if(r>=100){num(add(note,"Falha na conexão segura. TLS "),r-100);return;}
 if(r==5){add(note,"A API respondeu sem títulos. START para atualizar.");return;}
 if(r==7)add(note,"Falha de DNS. Confira a conexão do Xbox.");
 else if(r==8)add(note,"Falha ao conectar ao servidor.");
 else if(r==6)add(note,"A rede do Xbox não iniciou.");
 else num(add(note,"Falha na consulta. Código "),r);
#ifndef TEST_TRANSPORT
 if(netError29>0)num(add(note+strlen(note)," XNet "),(U)netError29);
#endif
}
static void showSource29(int id){
 char msg[108];char *p=add(add(msg,original35?"Original / ":"Abrindo "),id?provider29(id):"vídeo online");
 add(p,"...  B cancela entre tentativas.");status5(msg);
}
static void geteps(void){
 ee=en=select9=original35=explicit35=0;urls[0][0]=0;firstOriginal35[0]=0;providers[0][0][0]=0;
 char dest[144];add(add(num(add(dest,"/desktop/1.2.2/?page=getEpisodes&season="),seasons[ss]),"&idItem="),id5());
 status5("Carregando episódios...");
 int r=request5(dest,1);note[0]=0;
 if(r){errnet(r);return;}
 parse_episodes();
 if(only32){
  unsigned available=0;
  for(unsigned i=0;i<en;i++)if(up32(i)){
   if(available!=i){
    memcpy(providers[available],providers[i],sizeof providers[i]);firstOriginal35[available]=firstOriginal35[i];
    add(episodes[available],episodes[i]);add(urls[available],urls[i]);epnum[available]=epnum[i];
   }
   available++;
  }
  if(!available&&en){en=0;add(note,"Temporada sem Upbolt PT-BR. Cima / baixo troca a temporada.");return;}
  en=available;
 }
 if(en)prefer35();
 if(!en)add(note,"Nenhum episódio recebido. A para tentar de novo.");
 event12("API episodes parsed",en?0:5);
}
static void open5(void){
 ss=ee=sn=en=select9=original35=explicit35=0;urls[0][0]=summary[0]=note[0]=0;
 int cached=infoReady31();if(!cached)status5("Consultando detalhes...");char dest[130];add(add(dest,"/desktop/1.2.2/?page=viewItem&id="),id5());
 int r=0;
 if(cached){add(response,meta31);trace29("Details cache",1);}
 else r=request5(dest,0);
 note[0]=0;if(r){errnet(r);return;}
 details5();
 if(!sn){
  int up=up32(0);
  if(up||strstr(response,"data-more="))remember32(current(),up?1:-1);
  if(only32&&!up){
   rebuild33(1);
   add(note,"Upbolt PT-BR indisponível para este filme. BACK mostra todas as fontes.");return;
  }
  prefer35();
 }
 detail=1;if(sn)geteps();
 if(!sn||en){trace29("BR candidates",firstOriginal35[ee]);trace29("Original available",hasOriginal35(ee));}
}
static void changeSource29(void){
 static const int priority[]={6,8,9,2,1,3,4,5,7,10};
 int present[11]={0},choices[11]={0},n=1,at=0;
 for(int i=original35?firstOriginal35[ee]:0;i<(original35?MAX_BR17:firstOriginal35[ee])&&providers[ee][i][0];i++){
  int id=source17(providers[ee][i]);if(id>0&&id<=10)present[id]=1;
 }
 for(unsigned i=0;i<sizeof priority/sizeof priority[0];i++){
  int id=priority[i];if(!present[id])continue;
  if(select9==id)at=n;
  choices[n++]=id;
 }
 select9=choices[(at+1)%n];explicit35=select9!=0;
 if(n==1)add(note,"Sem outra fonte identificada para este título.");
}
static void watch29(void){
 if(only32&&!up32(ee)){add(note,"Sem Upbolt PT-BR neste item.");return;}
 audioChannels35=audioRate35=audioErrors35=audioFrames35=0;
 startStats32();clearStats33();
 trace29("Target Hz",60);
 resetCanvas31=1;hasVideo31=0;hits31=miss31=0;
 firstFrame31=0;playStart31=now();
 sourceWidth30=sourceHeight30=0;http12=0;
 int preferred=select9;
 if(!only32&&!explicit35)select9=0;
 int r=provider6(ee);
 if(r&&!firstFrame31&&!only32&&!explicit35&&!original35&&hasOriginal35(ee)&&!(keys()&0x2000)){
  original35=1;preferred=0;trace29("Fallback original",1);r=provider6(ee);
 }
 select9=preferred;
 playStart31=0;
 if(firstFrame31)trace29("First video frame ms",firstFrame31-1);
 trace29("Segment hits",hits31);trace29("Foreground segments",miss31);
 trace29("Segment wait ms",netWait32);trace29("Frames rendered",shown32);trace29("Late frames skipped",missed32);
 report33();
 trace29("Audio decoded Hz",audioRate35);trace29("Audio decoded channels",audioChannels35);
 trace29("Audio frames",audioFrames35);trace29("Audio errors",audioErrors35);
 trace29("Video width",sourceWidth30);trace29("Video height",sourceHeight30);note[0]=0;
 event12("Playback end",r);
 if(!r){add(note,"Reprodução encerrada.");return;}
 if(r==18&&lastHttp29){num(add(note,"Fonte indisponível. HTTP "),lastHttp29);return;}
 if(r==8&&http12==200){add(note,"Vídeo incompatível com o player. Y para trocar a fonte.");return;}
 if(r==6||r==7||r==8||r>=100){errnet(r);return;}
 if(r==26){add(note,"Fonte sem áudio AAC compatível. Y para trocar.");return;}
 if(r==16){add(note,"Sem fonte compatível. Tente atualizar os dados.");return;}
 if(r==23){add(note,"Lulustream indisponível. Y para trocar a fonte.");return;}
 if(r==14){add(note,"Playlist ou segmento incompatível. Y para trocar a fonte.");return;}
 if(r==11){add(note,"O servidor não aceitou leitura parcial do MP4.");return;}
 if(r==13){add(note,"Endereço de vídeo incompatível. Y para trocar a fonte.");return;}
 add(note,"Sem vídeo direto nesta fonte. Y para trocar a fonte.");
}
static int inputPanel32(U a){
 if(a&0x2000){panel32=0;return 0;}
 int cols=panel32==1?6:4,n=panel32==1?37:24;
 if(a&15){
  int j=key32+(a&1?-cols:a&2?cols:a&4?-1:1);
  if(j<0)j+=n;
  if(j>=n)j=panel32==1&&key32<36?36:j%n;
  key32=j;return 0;
 }
 if(panel32==2){
  if(a&0x300)section32=3-section32;
  if(a&0x1000){panel32=0;openList33(section32,genres32[key32].id*10+3);}
  return 0;
 }
 unsigned len=strlen(query32);
 if(a&0x4000){if(len)query32[len-1]=0;}
 else if((a&0x10)||((a&0x1000)&&key32==36)){
  if(!len){add(note,"Digite o título para pesquisar.");return 0;}
  add(title32,query32);panel32=0;openList33(3,3);
 }else if(len<30&&((a&0x1000)||((a&0x8000)&&len&&query32[len-1]!=' '))){
  query32[len]=(a&0x8000)?' ':keys32[key32];query32[len+1]=0;
 }
 return 0;
}
static int input29(U a){
 note[0]=0;
 if(panel32)return inputPanel32(a);
 if(a&0x2000){
  if(detail){detail=select9=0;original35=explicit35=0;}
  else if(!home30)openList33(0,3);
  else add(note,"START + BACK para sair.");
  return 0;
 }
 if(!detail){
  if(a&0x300){
   int sec=section30==3?0:section30;
   openList33((sec+(a&256?2:1))%3,3);return 0;
  }
  if(a&0x30000){
   int n=entries();
   if(n){row+=a&0x10000?-10:10;if(row<0)row=0;if(row>=n)row=n-1;}
   return 0;
  }
  if(a&0x20){
   only32=!only32;++epoch31;season32=0;row=0;
   rebuild33(0);add(note,only32?"Só Upbolt PT-BR":"Todas as fontes. Upbolt tem prioridade.");return 0;
  }
  if(a&0x10){
   if(!worker31&&!startNet29())worker31=launch31()==0;
   for(U i=0;i<count;i++)if(have32[i]<0)have32[i]=0;
   infoId31[0]=wantedInfo31[0]=0;refresh29();return 0;
  }
  if(a&0xc000){
   panel32=a&0x4000?1:2;key32=panel32==1?0:type32(sort31);
   section32=tab==1?2:1;return 0;
  }
  if(a&0x1000){
   if(entries())open5();
   else add(note,only32?"Nenhum Upbolt confirmado. BACK mostra todas as fontes.":"Sem resultados disponíveis.");
  }else if(a&15){
   if(home30&&(a&3)){tab=1-tab;if(!entries())tab=1-tab;row%=COLUMNS35;}
   else{
    int j=row+(a&1?-COLUMNS35:a&2?COLUMNS35:a&4?-1:1);
    if(j>=0&&j<entries())row=j;
    else if(entries()&&j>=entries())row=entries()-1;
    else if(j<0)row=0;
   }
   if(row>=entries())row=0;
  }
 }else if(sn&&(a&0x303)){
  if(sn>1){ss=(ss+(a&0x101?sn-1:1))%sn;geteps();}
 }else if(en&&(a&0x30000)){
  ee+=a&0x10000?-5:5;if(ee<0)ee=0;if(ee>=(int)en)ee=(int)en-1;prefer35();
 }else if(en&&(a&12)){
  ee=(ee+(a&4?en-1:1))%en;prefer35();
 }else if(sn&&!en){if(a&0x1000)geteps();}
 else if((a&0x4000)&&!only32&&hasOriginal35(ee)&&hasBR35(ee)){
  original35=!original35;select9=0;explicit35=1;
 }else if((a&0x1000)&&!playable35(ee)){
  int old=ee;infoId31[0]=0;
  if(sn){geteps();if(en){ee=old<(int)en?old:0;prefer35();}}else{detail=0;open5();}
  if(!*note)add(note,playable35(ee)?"Fonte encontrada. A para assistir.":"O catálogo ainda não oferece uma fonte compatível.");
 }
 else if(a&0x8000){
  if(only32)add(note,"Filtro Upbolt. B e depois BACK libera outras fontes.");
  else changeSource29();
 }else if(a&0x1000)watch29();
 return 0;
}
#ifdef CINE_HD_CHECK
#include "bench34.h"
#endif
#ifdef CINE_API_CHECK
#include "probe29.h"
#endif
static void ui5(void){
 busy29=1;display5();
#ifndef TEST_TRANSPORT
 first26();log6("26 Interface online pronta\r\n");
#endif
#ifdef CINE_HD_CHECK
 benchmark34();return;
#endif
 // The first flip publishes the surface. The second also submits it to XAM.
 if(!startNet29()){
  int rc=launch31();worker31=rc==0;trace29("Worker",rc);
 }
 refresh29();
#ifndef TEST_TRANSPORT

#ifdef CINE_API_CHECK
 probeApi29();
 detail=0;openList33(0,3);
 input29(0x200);
 for(int j=0;j<7;j++)input29(0x20000);
 trace29("Film beyond sixty",row);display5();
 row=entries()-1;trace29("Last film id",digits(id5()));display5();
 input29(0x200);row=entries()-1;trace29("Last series id",digits(id5()));display5();
 input29(0x2000);trace29("B home",home30);
 input29(0x8000);input29(8);display5();input29(0x1000);
 uint64_t deadline=now()+14000000;
 while(genrePage33==1&&now()<deadline){workMenu31();pause_ms(12);finishJob31();}
 trace29("Genre",sort31/10);trace29("Genre entries",entries());
 deadline=now()+12000000;
 while(genrePage33&&entries()<90&&now()<deadline){workMenu31();pause_ms(12);finishJob31();}
 trace29("Genre continuous",entries());
 input29(0x4000);
 for(const char *c="ARANHA";*c;c++){key32=*c-'A';input29(0x1000);}
 display5();uint64_t tsearch=now();input29(0x10);
 trace29("Search ms",(int)((now()-tsearch)/1000));trace29("Search results",entries());
 input29(0x20);trace29("Search filtered",entries());
 deadline=now()+10000000;
 int left32=remaining33();
 while(remaining33()>left32-3&&now()<deadline){workMenu31();pause_ms(12);finishJob31();}
 trace29("Checks completed",left32-remaining33());
 input29(0x2000);input29(0x1000);trace29("Default provider",select9);
 input29(0x4000);input29(256);trace29("Full HD preference",quality30);
 input29(0x2000);trace29("B exit",input29(0x2000));
 return;
#endif
#ifdef CINE_STREAM_CHECK
 trace29("Target Hz",60);
 status5("Teste HLS por HTTPS");
 audioChannels35=audioRate35=audioErrors35=audioFrames35=0;
 startStats32();clearStats33();
 int rc=hls6(WEBTEST,2);trace29("Frames skipped",missed32);trace29("Wait ms",netWait32);trace29("Segment hits",hits31);
 event12("Probe HLS",rc);report33();
 trace29("Queued audio",queued);trace29("Submitted audio",played);
 audioChannels35=audioRate35=audioErrors35=audioFrames35=0;
 startStats32();clearStats33();
 rc=hls6(WEBTEST,1);event12("Steady HLS",rc);report33();
 trace29("Steady queued",queued);trace29("Steady played",played);
 display5();
#endif
#endif
 U prev=keys(),idle=0;
 uint64_t t0=now(),last=t0,worst=0,repeat=t0,heldAt=0;
 int captured=0;
 for(;;){
  pause_ms(8);
  uint64_t t=now();
  if(t>last&&t-last>worst)worst=t-last;
  last=t;
  U k=keys(),a=k&~prev;prev=k;
  if((k&0x30)==0x30)break;
  if((a&15)||!(k&15))heldAt=t+400000;
  else if(t>=heldAt&&(!detail||(en&&(k&12)))&&!(k&~15u)){a|=k&15;heldAt=t+135000;}
  int dirty=finishJob31();
  if(a){
   rest31=t;
   if(input29(a))break;
   prev=keys();dirty=1;
   last=now();
  }
  workMenu31();
  if(dirty){display5();repeat=now();}
  else if(t-repeat>=125000){repeat31();repeat=t;}
  if(++idle==55){
   trace29("55 loops ms",(int)((now()-t0)/1000));
   trace29("Max poll gap ms",(int)(worst/1000));
  }
  if(!captured&&!detail&&count&&home30&&(shown31()==2*COLUMNS35||t-t0>30000000)){
   captured=1;trace29("Posters",shown31());trace29("Disk posters",disk35);trace29("Poster TLS reused",reuses31);
   trace29("Load ms",(int)((now()-t0)/1000));
   trace29("Max poll gap with covers ms",(int)(worst/1000));capture28();
  }
 }
 trace29("Index size",count);trace29("Downloaded posters",downloads31);
}
