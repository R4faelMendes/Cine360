// Browsing and title searches use the in-memory library. Only artwork,
// new listings, genre membership, details and provider checks need I/O.
static char infoId31[12],wantedInfo31[12],meta31[sizeof response],coverKey31[64];
static uint64_t rest31,infoAt31,lastListing33,lastCheck32;
static unsigned disk35,downloads31,reuses31,epoch31,taskEpoch31;
static int scanAt32,season32,refresh33,genrePage33,fetchType33,fetchPage33,fetchGenre33;
static int listingPage33,changed33;
static uint64_t coolOff37;
static int infoReady31(void){
 return entries()&&infoId31[0]&&!strcmp(infoId31,id5())&&now()-infoAt31<45000000;
}
static void openList33(int sec,int order){
 pendingPage41=0;++epoch31;season32=0;refresh33=0;genrePage33=order>=10?1:0;
 detail=select9=0;note[0]=0;rest31=now();
 if(sec==4){historyList37();return;}
 if(sec==LATER40){
  laterList40(0);
  if(laterStore40!=1)add(note,laterStore40?"Lista no cache deste Xbox. Limpar o cache pode apagá-la.":"Sem armazenamento. Lista válida apenas nesta sessão.");
  return;
 }
 list33(sec,order);
 if(genrePage33&&!worker31){add(note,"Rede indisponível para categorias.");genrePage33=0;}
 if(sec==3&&!entries()&&!length33[0])add(note,"Nenhum resultado. X para pesquisar de novo.");
}
static void refresh29(void){
 uint64_t t=now();
 if(!count){snapshotLoad33();readMatches36();loadHistory37();loadLater40();trace29("Later storage",laterStore40);trace29("History storage",historyStore37);}
 busy29=0;openList33(0,3);
 trace29("Visible films",sizes33[0]);trace29("Visible series",sizes33[1]);
 trace29("Index ms",(int)((now()-t)/1000));trace29("Catalog titles",count);
 trace29("Indexed films",length33[0]);trace29("Indexed series",length33[1]);
 refresh33=worker31?1:0;listingPage33=1;changed33=0;
 if(!worker31)add(note,"Catálogo carregado. Confira a rede e aperte START para reconectar.");
}
static void listUrl33(char *url){
 char *p=num(add(url,"https://" SERVER "/desktop/1.2.2/?page=getItems&type="),fetchType33);
 num(add(num(add(p,"&genre="),fetchGenre33),"&sorting=3&pagination="),fetchPage33);
}
static int acceptListing33(void){
 int cards=0,newItems=0,matched=0;
 if(!job31.status&&job31.length<sizeof response){
  char *q=(char*)job31.bytes;
  while(cards<30&&(q=find5(q,"onclick=\"openItem("))){
   char *name=find5(q,"<h3 class=\"title\">");
   if(!name||!digits(q))continue;
   char id[12],label[128],art[64];
   num(id,digits(q));copy5(label,name,sizeof label,'<');readArt31(art,q,name);
   q=name;cards++;
   U before=count;
   int i=addTitle33(fetchType33-1,id,label,art,!fetchGenre33);
   if(i<0)continue;
   if(count>before)newItems++;
   if(fetchGenre33&&genreSeen33[i]!=genreEpoch33){
    genreSeen33[i]=genreEpoch33;include33(tab,i);matched++;
   }
  }
 }
 lastListing33=now();
 if(fetchGenre33){
  if(cards==30&&matched&&fetchPage33<1500)genrePage33++;
  else genrePage33=0;
  if(job31.status)add(note,"Erro de rede ao carregar a categoria.");
  else if(!genrePage33&&!length33[tab])add(note,"Nenhum título nesta categoria.");
  return fetchPage33==1||!genrePage33||(matched&&entries()<=40)||fetchPage33%10==0;
 }
 changed33+=newItems;
 // Stop enrichment as soon as the current release list meets this snapshot.
 if(cards==30&&newItems==30&&listingPage33<1500)listingPage33++;
 else{refresh33++;listingPage33=1;}
 if(refresh33>2){
  refresh33=0;
  if(changed33){
   int t=tab,focus=entries()?current():-1;
   list33(0,3);tab=t;
   for(int j=0;j<entries();j++)if(item30(tab,j)==focus){row=j;break;}
   trace29("New titles",changed33);
  }
  if(job31.status)add(note,"Sem atualização online. Catálogo salvo disponível.");
  return 1;
 }
 return 0;
}
static int finishPage41(void){
 if(!pendingPage41||taskEpoch31!=epoch31||sort31!=HD41||detail)return 0;
 U series=pendingPage41-1,before=cardCount41;
 pendingPage41=0;
 trace29("HD listings HTTP",job31.http);
 if(job31.status||!job31.bytes||!job31.length||job31.length>2097152){
  add(note,"Não foi possível consultar a página. Tente de novo.");
  return 1;
 }
 uint64_t t=now();
 int r=moreHD41(series,(char*)job31.bytes);
 trace29("HD match ms",(int)((now()-t)/1000));
 if(r)add(note,"Página sem títulos reconhecidos.");
 else if(before==cardCount41)add(note,"Nenhuma correspondência nova nesta página.");
 else{
  // Maintain focus while the user browses. Do not reset the visible grid.
  for(U j=before;j<cardCount41;j++)include33(0,cards41[j].item);
  unchecked33[0]=0;
  num(add(note,"Adicionados ao fim da lista nesta sessão  +"),cardCount41-before);
 }
 return 1;
}
static int finishJob31(void){
 if(!worker31||state31()!=DONE31)return 0;
 int repaint=0;
 if(job31.kind==LISTHD41)repaint=finishPage41();
 else if(job31.kind==PREPARE40){
  if(detail&&taskEpoch31==epoch31)finishPrepare40();
 }else if(job31.kind==LARGE35){
  if(!job31.status){
   add(largeKey35,requested35);memcpy(detailArt35,job31.pixels,sizeof detailArt35);
   repaint=detail&&entries()&&!strcmp(art30[current()],largeKey35);
  }
 }else if(job31.kind==COVER31){
  if(!job31.status){if(job31.disk)disk35++;else downloads31++;reuses31+=job31.reused;}
  storeCover31(coverKey31,job31.status);repaint=visible31(coverKey31);
 }else if(taskEpoch31==epoch31&&!detail){
  if(job31.kind==PAGE31)repaint=acceptListing33();
  else if(job31.kind==CHECK32||job31.kind==SEASON32){
   char *body=(char*)job31.bytes;
   if(job31.http==429||job31.http==403)coolOff37=now()+300000000;
   int series=job31.kind==SEASON32;
   static U checkSeasons[32],checkCount,checkNext;
   if(!series){
    checkCount=checkNext=0;
    char *p=body;
    while(!job31.status&&checkCount<32&&(p=find5(p,"select-season\" data-season=\""))){
     U season=digits(p);
     if(*p>='0'&&*p<='9'&&season<100000)checkSeasons[checkCount++]=season;
    }
   }
   int valid=!job31.status&&job31.length;
   int ok=valid&&(series||!checkCount)&&scan32(body,series);
   if(ok&&series)chosenSeason36[scanAt32]=(U)(season32-1);
   if(!ok&&checkNext<checkCount)season32=(int)checkSeasons[checkNext++]+1;
   else{
    season32=0;
    addMatch33(scanAt32,ok?1:valid?-1:-2);
    if(ok)saveMatch36(scanAt32,1);
    else if(valid&&!series&&!kind[scanAt32]&&strstr(body,"data-more="))saveMatch36(scanAt32,-1);
    repaint=ok||!remaining33()||remaining33()%10==0;
   }
   lastCheck32=now();
  }else if(job31.kind==INFO31&&!job31.status&&job31.length<sizeof meta31&&
    (strstr((char*)job31.bytes,"data-more=")||strstr((char*)job31.bytes,"select-season"))){
   memcpy(meta31,job31.bytes,job31.length+1);add(infoId31,wantedInfo31);infoAt31=now();
  }
 }
 publish31(FREE31);return repaint;
}
static int requestArt33(char *url,int q){
 if(q<0||!art30[q][0]||coverSlot31(art30[q])>=0)return 0;
 add(coverKey31,art30[q]);
 if(doc39[q])add(url,doc39[q]->poster);
 else add(add(url,"https://image.tmdb.org/t/p/w185"),coverKey31);
 return startJob31(COVER31,url);
}
static void workMenu31(void){
 if(!worker31||state31()!=FREE31||panel32||!count)return;
 char url[512];taskEpoch31=epoch31;
 if(detail){
  if(!entries())return;
  const char *key=art30[current()];
  if(requestArt33(url,current()))return;
  if(!hdDetail41&&!doc39[current()]&&(!sn||ee<(int)en)&&now()-rest31>=140000){
   prepare40((unsigned)ee);
   if(state31()!=FREE31)return;
  }
  if(!doc39[current()]&&*key&&strcmp(largeKey35,key)&&strcmp(requested35,key)&&now()-rest31>=250000){
   add(requested35,key);add(add(url,"https://image.tmdb.org/t/p/w342"),key);
   startJob31(LARGE35,url);
  }
  return;
 }
 if(sort31==HD41&&pendingPage41){
  U series=pendingPage41-1;
  pageUrl41(url,series,page41[series]);
  startJob31(LISTHD41,url);return;
 }
 if(genrePage33==1){
  fetchType33=section30;fetchGenre33=sort31/10;fetchPage33=1;
  listUrl33(url);startJob31(PAGE31,url);return;
 }
 if(now()-rest31<85000)return;
 if(entries()&&requestArt33(url,current()))return;
 if(sort31!=HD41&&entries()&&mega38(current())&&now()-rest31>320000&&!infoReady31()&&strcmp(wantedInfo31,id5())){
  add(wantedInfo31,id5());add(add(url,"https://" SERVER "/desktop/1.2.2/?page=viewItem&id="),id5());
  startJob31(INFO31,url);return;
 }
 for(int k=0;k<2*COLUMNS35;k++)if(requestArt33(url,indexCard30(k/COLUMNS35,k%COLUMNS35)))return;
 if((genrePage33||refresh33)&&now()-lastListing33>(genrePage33?2200000u:400000u)){
  fetchType33=genrePage33?section30:refresh33;
  fetchGenre33=genrePage33?sort31/10:0;
  fetchPage33=genrePage33?genrePage33:listingPage33;
  listUrl33(url);startJob31(PAGE31,url);return;
 }
 if(section30<4&&now()>=coolOff37){
  int idle=section30<=2&&sort31<10&&entries()>row+40;
  if(now()-lastCheck32<(idle?1600000u:350000u))goto moreCovers37;
  if(season32){
   add(add(num(add(url,"https://" SERVER "/desktop/1.2.2/?page=getEpisodes&season="),season32-1),"&idItem="),ids[scanAt32]);
   startJob31(SEASON32,url);return;
  }
  scanAt32=nextCheck33();
  if(scanAt32>=0){
   add(add(url,"https://" SERVER "/desktop/1.2.2/?page=viewItem&id="),ids[scanAt32]);
   startJob31(CHECK32,url);return;
  }
 }
moreCovers37:
 if(now()-rest31>700000){
  int step=home30?COLUMNS35:COLUMNS35*2;
  for(int i=0;i<COLUMNS35;i++)if(requestArt33(url,item30(tab,(row/step+1)*step+i)))return;
 }
}
