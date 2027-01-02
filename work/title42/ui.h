static int tab,row,detail,ss,ee,busy29;
static char note[128];
static const char *provider29(int id){(void)id;return "Upbolt";}
static int request5(char *endpoint,int posting){
 add(host6,SERVER);post=posting;range_mode=0;add(path,endpoint);int r=check();post=0;
 event12(strstr(endpoint,"viewItem")?"API item":strstr(endpoint,"getEpisodes")?"API episodes":"API home",r);
 return r;
}
#include "filter32.h"
#include "library33.h"
#include "matches36.h"
#include "storage37.h"
static const char *title5(int i){return live[i];}
static const char *id5(void){return ids[current()];}
#include "routes38.h"
#include "episodes38.h"
#include "hdroute41.h"
static int hasBR35(unsigned ep){return ep<128&&(firstOriginal35[ep]||urls[ep][0]);}
static int playable35(unsigned ep){return ep<128&&(!sn||ep<en)&&(hdDetail41||doc39[current()]||hasBR35(ep)||pob38(ep));}
static void prefer35(void){
 original35=0;select9=6;
}
#include "menu30.h"
static void status5(const char *s){if(!opening40){add(note,s);display5();}}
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
 char msg[108];char *p=add(add(msg, "Abrindo "),id?provider29(id):"vídeo online");
 add(p,"...  B cancela entre tentativas.");status5(msg);
}
static void geteps(void){
 ee=en=select9=original35=0;note[0]=0;
 memset(epP38,0,sizeof epP38);
 urls[0][0]=0;firstOriginal35[0]=0;providers[0][0][0]=0;
 if(hdDetail41){hdEpisodes41();prefer35();return;}
 status5("Carregando episódios...");
 int r=0;
 if(megaSeries38){
  char dest[144];add(add(num(add(dest,"/desktop/1.2.2/?page=getEpisodes&season="),seasons[ss]),"&idItem="),id5());
  r=request5(dest,1);
  if(!r){
   parse_episodes();unsigned available=0;
   for(unsigned i=0;i<en;i++)if(up32(i)||urls[i][0]){
    if(available!=i){
     memcpy(providers[available],providers[i],sizeof providers[i]);firstOriginal35[available]=firstOriginal35[i];
     add(episodes[available],episodes[i]);add(urls[available],urls[i]);epnum[available]=epnum[i];
    }
    available++;
   }
   en=available;
  }
 }
 extraEpisodes38();note[0]=0;
 if(en)prefer35();
 else if(r)errnet(r);
 else add(note,"Nenhum episódio nesta temporada. LB / RB troca a temporada.");
 trace29("Merged episodes",en);
}
static const Public39 *docPart40[128];
static void showSeries40(const Public39 *d){
 const Play37 *last=latest37(current());
 sn=1;seasons[0]=1;
 for(unsigned j=0;j<sizeof parts40/sizeof parts40[0]&&en<128;j++)if(parts40[j].group==d->id){
  const Public39 *part=&parts40[j].info;
  docPart40[en]=part;epnum[en]=en+1;
  copy5(episodes[en],(char*)part->title,sizeof episodes[en],0);
  if(last&&last->episode==epnum[en])ee=(int)en;
  en++;
 }
}
static void chooseEpisode41(void){
 const Play37 *p=latest37(current());
 U season=p?p->season:chosenSeason36[current()];
 for(unsigned i=0;i<sn;i++)if(seasons[i]==season){ss=(int)i;break;}
 geteps();
 if(p&&season==seasons[ss])for(unsigned i=0;i<en;i++){
  if(epnum[i]==p->episode){ee=(int)i;prefer35();break;}
 }
}
static void openHD41(void){
 U i=current();active38=NULL;ss=ee=sn=en=0;
 if(kind[i]){
  status5("Consultando temporadas no RedeCanais HD...");
  int r=hdSeasons41(i,1);
  if(r||!sn){
   if(r&&r!=38)errnet(r);
   else add(note,"Nenhum episódio disponível nesta série.");
   return;
  }
 }
 hdDetail41=detail=1;note[0]=0;
 add(summary,digits(ids[i])==66630157?"Gravação de cinema (HDCAM). A imagem e o som podem ter baixa qualidade.":
     "O Cine360 confere se há uma opção dublada antes de iniciar o vídeo.");
 if(sn)chooseEpisode41();
}
static void open5(void){
 hdDetail41=0;
 if(pendingPage41){pendingPage41=0;++epoch31;}
 ss=ee=sn=en=select9=original35=0;
 urls[0][0]=summary[0]=note[0]=playPath38[0]=0;
 memset(providers[0],0,sizeof providers[0]);firstOriginal35[0]=0;
 pending40[0]=resolved40[0]=0;
 active38=lookup38[current()];megaSeries38=0;
 if(sort31==HD41&&slot41[current()]){openHD41();return;}
 const Public39 *doc=doc39[current()];
 if(doc){
  char *p=add(summary,minas39(doc->media)?"TV Assembleia   /   Assembleia Legislativa de Minas Gerais":"TV Câmara   /   Câmara dos Deputados");
  if(kind[current()])showSeries40(doc);
  else if(*doc->date)add(add(p,"   /   "),doc->date);
  detail=1;select9=0;return;
 }
 int r=0,mega=mega38(current());
 if(mega){
  if(infoReady31()){add(response,meta31);trace29("Details cache",1);}
  else{
   status5("Consultando detalhes...");
   char dest[130];add(add(dest,"/desktop/1.2.2/?page=viewItem&id="),id5());
   r=request5(dest,0);
  }
  if(!r){
   details5();
   if(active38&&active38->year){
    char *p=response;
    while((p=find5(p,"<li class=\"list-inline-item\">"))){
     U y=digits(p);if(y<1880||y>2200)continue;
     if(y!=active38->year){trace29("Year mismatch",y);active38=NULL;}
     break;
    }
   }
  }
 }
 note[0]=0;
 if(r&&!active38){if(slot41[current()])openHD41();else errnet(r);return;}
 if(!kind[current()]){
  sn=0;int up=up32(0)||urls[0][0];
  if(mega&&!r&&(up||strstr(response,"data-more=")))remember32(current(),up?1:-1);
  if(!up&&!pob38(0)){
   if(slot41[current()]){openHD41();return;}
   if(have32[current()]==-1)saveMatch36(current(),0);
   if(!section30)rebuild33(1);
   add(note,"Sem áudio em português disponível para este filme.");return;
  }
  prefer35();
 }else{
  megaSeries38=mega&&!r&&sn>0;
  if(active38&&*active38->slug){status5("Conferindo temporadas...");seasons38();note[0]=0;}
  if(!sn&&slot41[current()]){openHD41();return;}
  if(!sn){add(note,"A série ainda não tem temporadas acessíveis.");return;}
 }
 if(!*summary&&active38){
  char *p=summary;
  if(active38->year)p=add(num(p,active38->year),"   /   ");
  add(p,sn?"Escolha um episódio para consultar o vídeo.":"Ao dar play, o Cine360 procura um vídeo compatível.");
 }
 detail=1;
 if(sn)chooseEpisode41();
 if(sn&&!en&&slot41[current()]){detail=0;openHD41();return;}
 if(!sn||en){
  trace29("BR candidates",firstOriginal35[ee]);trace29("Original available",hasOriginal35(ee));
  trace29("PobreFlix option",!!pob38(ee));trace29("NetMirror option",mirror38(ee));
 }
}

#include "auto38.h"
static void watch29(int restart){
 if(!playable35(ee)){add(note,"Sem vídeo neste item.");return;}
 audioChannels35=audioRate35=audioErrors35=audioFrames35=0;
 startStats32();clearStats33();
 stamp33=totalView33=0;
 resumeMs37=restart?0:resumePoint37(episode37(ee));
 trace29("Target Hz",60);
 resetCanvas31=1;hasVideo31=0;hits31=miss31=0;
 firstFrame31=0;playStart31=now();
 sourceWidth30=sourceHeight30=0;http12=0;
 int preferred=select9;
 initialPreview40=0;opening40=1;spins40=0;display5();startWait40();
 int r=0;
 if(doc39[current()]){
  char link[512];add(link,(sn?docPart40[ee]:doc39[current()])->media);
  status5("Abrindo documentário...");
  r=camMedia39(link)||minas39(link)?play_url6(link):13;trace29("Documentary result",r);
 }else if(hdDetail41)r=playHD41();
 else{
  r=automatic38();
  if(r&&!firstFrame31&&slot41[current()]&&!(keys()&0x2000)){
   int hd=playHD41();
   if(hd!=38)r=hd;
  }
 }
 endWait40();opening40=0;trace29("Loading updates",spins40);
 select9=preferred;
 playStart31=0;
 if(initialPreview40)trace29("First preview ms",initialPreview40-1);
 if(firstFrame31)trace29("First video frame ms",firstFrame31-1);
 trace29("Segment hits",hits31);trace29("Foreground segments",miss31);
 trace29("Segment wait ms",netWait32);trace29("Frames rendered",shown32);trace29("Late frames skipped",missed32);
 report33();
 trace29("Audio decoded Hz",audioRate35);trace29("Audio decoded channels",audioChannels35);
 trace29("Audio frames",audioFrames35);trace29("Audio errors",audioErrors35);
 trace29("Video width",sourceWidth30);trace29("Video height",sourceHeight30);note[0]=0;
 event12("Playback end",r);
 resumeMs37=0;
 if(firstFrame31&&shown32){
  int saved=record37(digits(id5()),sn?seasons[ss]:0,sn?epnum[ee]:0,stamp33,totalView33);
  trace29("History saved",saved);
  if(section30==4)historyList37();
  if(!saved&&!r){add(note,"Sem gravação local. Histórico somente nesta sessão.");return;}
 }
 if(!r){
  if(worstWait37<200000)add(note,"Reprodução encerrada.");
  else if(waitingNet37>waitingVideo37)add(note,"A reprodução pausou enquanto o Xbox aguardava dados da rede.");
  else add(note,"O player precisou de mais tempo para preparar o vídeo.");
  return;
 }
 if(r==18&&lastHttp29){num(add(note,"Fonte indisponível. HTTP "),lastHttp29);return;}
 if(r==8&&http12==200){add(note,"Vídeo incompatível com o player.");return;}
 if(r==6||r==7||r==8||r>=100){errnet(r);return;}
 if(r==38){add(note,"Áudio em outro idioma ou faixa em português indisponível.");return;}
 if(r==26){add(note,"Sem áudio AAC compatível em português.");return;}
 if(r==16){add(note,"Sem vídeo com áudio em português disponível agora.");return;}
 if(r==14){add(note,"Playlist ou segmento incompatível.");return;}
 if(r==11){add(note,"O servidor não aceitou leitura parcial do MP4.");return;}
 if(r==13){add(note,"Endereço de vídeo incompatível.");return;}
 add(note,"Sem vídeo direto nesta fonte.");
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
  if(a&0x80){panel32=0;openList33(1,HD41);return 0;}
  if(a&0x4000){panel32=0;openList33(1,DOCS39);return 0;}
  if(a&0x8000){panel32=0;openList33(1,NEW40);return 0;}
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
  if(detail){detail=select9=0;original35=0;if(section30==LATER40)laterList40(row);}
  else if(!home30)openList33(0,3);
  else add(note,"START + BACK para sair.");
  return 0;
 }
 if((detail&&(a&0x4000))||(!detail&&(a&0x40))){
  if(!entries())return 0;
  U key=digits(id5());int saved=toggleLater40(key),added=inLater40(key)>=0;
  if(saved<0)add(note,"Lista cheia. Remova um título antes de salvar outro.");
  else if(!saved)add(note,"Sem gravação local. Alteração válida só nesta sessão.");
  else add(note,added?"Adicionado a Assistir mais tarde.":"Removido de Assistir mais tarde.");
  if(!detail&&section30==LATER40)laterList40(row);
  return 0;
 }
 if(!detail){
  if(a&0x80){openList33(section30==LATER40?0:LATER40,3);return 0;}
  if(a&0x20){
   openList33(section30==4?0:4,3);
   if(section30==4&&historyStore37!=1)
    add(note,historyStore37?"Histórico no cache deste Xbox. Limpar o cache pode apagá-lo.":"Sem armazenamento local. Histórico somente nesta sessão.");
   return 0;
  }
  if(a&0x300){
   int sec=section30==LATER40?3:section30>=3?0:section30;
   sec=(sec+(a&256?3:1))%4;
   openList33(sec==3?LATER40:sec,3);return 0;
  }
  if(a&0x30000){
   int n=entries();
   if(n){row+=a&0x10000?-10:10;if(row<0)row=0;if(row>=n)row=n-1;}
   return 0;
  }
  if(sort31==HD41&&(a&0x8010)){
   U series=!!(a&0x8000);
   if(!worker31)add(note,"Rede indisponível. Volte ao início e aperte START para reconectar.");
   else if(pendingPage41)add(note,"Consultando a página anterior. Aguarde.");
   else if(!page41[series]||cardCount41>=MAX_HD41)add(note,"Fim da lista disponível.");
   else{
    pendingPage41=series+1;
    add(note,series?"Conferindo mais séries...":"Conferindo mais filmes...");
   }
   return 0;
  }
  if(a&0x10){
   if(!worker31&&!startNet29())worker31=launch31()==0;
   for(U i=0;i<count;i++)if(have32[i]<0)have32[i]=0;
   idleBudget37=60;
   infoId31[0]=wantedInfo31[0]=0;refresh29();return 0;
  }
  if(a&0xc000){
   panel32=a&0x4000?1:2;key32=panel32==1?0:type32(sort31);
   section32=tab==1?2:1;return 0;
  }
  if(a&0x1000){
   if(entries())open5();
   else add(note,"Nenhum vídeo confirmado.");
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
 else if((a&0x1000)&&!playable35(ee)){
  int old=ee;infoId31[0]=0;
  if(sn){geteps();if(en){ee=old<(int)en?old:0;prefer35();}}else{detail=0;open5();}
  if(!*note)add(note,playable35(ee)?"Fonte encontrada. A para assistir.":"O catálogo ainda não oferece uma fonte compatível.");
 }
 else if(a&0x1000)watch29(0);
 else if((a&0x8000)&&resumePoint37(episode37(ee)))watch29(1);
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
#ifdef CINE_NEW_CHECK
 input29(0x8000);input29(0x8000);trace29("New titles",entries());
 uint64_t end40=now()+16000000;
 while(worker31&&shown31()<2*COLUMNS35&&now()<end40){workMenu31();pause_ms(10);finishJob31();}
 display5();capture28();trace29("New covers",shown31());
 for(int type=0;type<2;type++){
  for(row=0;row<entries();row++){
   int q=current();if(doc39[q]||kind[q]!=(U)type)continue;
   input29(0x1000);
   trace29(type?"New series detail":"New movie detail",detail&&playable35(ee));
   if(detail){trace29("New BR options",firstOriginal35[0]);inspectHls29(6);input29(0x2000);}
   break;
  }
 }
 log6("New checks done\r\n");return;
#endif
#ifdef CINE_WEB_CHECK
 checkWeb40();log6("Web check done\r\n");return;
#endif
 history37.count=0;later40.count=0;
 input29(0x8000);input29(0x8000);trace29("New PT cards",entries());input29(0x2000);
 if(entries()>5){
  for(int i=0;i<5;i++){row=i;input29(0x40);}
  tab=1;row=0;if(entries())input29(0x40);
  loadLater40();input29(0x80);
  trace29("Later round trip",section30==LATER40&&entries()==6);
  uint64_t deadline40=now()+8000000;
  while(worker31&&shown31()<6&&now()<deadline40){workMenu31();pause_ms(10);finishJob31();}
  display5();capture28();input29(0x40);trace29("Later after remove",entries());
  input29(0x2000);
 }
 probeApi29();
 // Test only, with a separate local file. The release never seeds viewing data.
 detail=0;openList33(0,3);
 if(sizes33[0]>2&&sizes33[1]>1){
  U movie=digits(ids[item30(0,0)]),series=digits(ids[item30(1,0)]);
  int ok=record37(movie,0,0,5900000,6000000);
  ok&=record37(digits(ids[item30(0,1)]),0,0,2159000,5630000);
  ok&=record37(series,1,1,2320000,2350000);
  ok&=record37(series,1,2,517000,1980000);
  loadHistory37();input29(0x20);
  trace29("History round trip",ok&&entries()==3&&completed37(played37(movie,0,0,0))&&
    resumePoint37(played37(series,1,2,0))==517000);
  uint64_t until37=now()+6000000;
  while(worker31&&shown31()<entries()&&now()<until37){workMenu31();pause_ms(10);finishJob31();}
  display5();capture28();input29(0x2000);
  trace29("History B home",home30);
 }
 detail=0;openList33(0,3);
 input29(0x200);
 for(int j=0;j<7;j++)input29(0x20000);
 trace29("Film beyond sixty",row);display5();
 row=entries()?entries()-1:0;trace29("Last film id",digits(id5()));display5();
 input29(0x200);row=entries()?entries()-1:0;trace29("Last series id",digits(id5()));display5();
 input29(0x2000);trace29("B home",home30);
 input29(0x8000);input29(8);display5();input29(0x1000);
 uint64_t deadline=now()+14000000;
 while(genrePage33==1&&now()<deadline){workMenu31();pause_ms(12);finishJob31();}
 trace29("Genre",sort31/10);trace29("Genre entries",entries());
 deadline=now()+12000000;
 while(genrePage33&&length33[tab]<90&&now()<deadline){workMenu31();pause_ms(12);finishJob31();}
 trace29("Genre continuous",length33[tab]);
 input29(0x4000);
 for(const char *c="ARANHA";*c;c++){key32=*c-'A';input29(0x1000);}
 display5();uint64_t tsearch=now();input29(0x10);
 trace29("Search ms",(int)((now()-tsearch)/1000));trace29("Search results",entries());
 trace29("Search pending",remaining33());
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
 resumeMs37=15000;rc=hls6(WEBTEST,1);resumeMs37=0;trace29("Resumed last ms",stamp33);event12("Steady HLS",rc);report33();
 trace29("Steady queued",queued);trace29("Steady played",played);
 display5();
#endif
#endif
 U prev=menuKeys40(),idle=0;
 uint64_t t0=now(),last=t0,worst=0,repeat=t0,heldAt=0;
 int captured=0;
 for(;;){
  pause_ms(8);
  uint64_t t=now();
  if(t>last&&t-last>worst)worst=t-last;
  last=t;
  U k=menuKeys40(),a=k&~prev;prev=k;
  if((k&0x30)==0x30)break;
  if((a&15)||!(k&15))heldAt=t+400000;
  else if(t>=heldAt&&(!detail||(en&&(k&12)))&&!(k&~15u)){a|=k&15;heldAt=t+135000;}
  int dirty=finishJob31();
  if(a){
   rest31=t;
   if(input29(a))break;
   prev=menuKeys40();dirty=1;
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
