// Four first pages are pinned. Other pages replace each other in a ring.
// No HTTP result may change the visible section after navigation or B.
typedef struct {
 int sec,pg,sort,n;
 char id[30][12],name[30][88],art[30][64];
} Page31;
static Page31 pages31[14];
static int sort31=3,pending31,want31,sorting31,fetchSec31,fetchPg31,fetchSort31;
static unsigned nextPage31,pageHits31,epoch31,taskEpoch31;
static char infoId31[12],wantedInfo31[12],meta31[sizeof response];
static uint64_t infoAt31,rest31;
static int refreshStep31,refreshSort31,refreshOk31,lateSeries31;
static char coverKey31[64];
static unsigned downloads31,reuses31;
static void errnet(int);
static void display5(void);
static Page31 *lookupPage31(int sec,int pg,int sort){
 for(int i=0;i<14;i++){
  Page31 *p=pages31+i;
  if(p->n&&p->sec==sec&&p->pg==pg&&p->sort==sort)return p;
 }
 return NULL;
}
static Page31 *parsePage31(char *q,int sec,int pg,int order){
 Page31 tmp={0};tmp.sec=sec;tmp.pg=pg;tmp.sort=order;
 while(tmp.n<30&&(q=find5(q,"onclick=\"openItem("))){
  char *t=find5(q,"<h3 class=\"title\">");if(!t||!digits(q))continue;
  int n=tmp.n++;num(tmp.id[n],digits(q));copy5(tmp.name[n],t,88,'<');
  readArt31(tmp.art[n],q,t);q=t;
 }
 if(!tmp.n)return NULL;
 int slot=pg==1?sec-1+(order==3?0:2):4+(nextPage31++%10);
 pages31[slot]=tmp;return pages31+slot;
}
static void append31(Page31 *p){
 if(!p)return;
 for(int n=0;n<p->n&&count<60;n++,count++){
  add(ids[count],p->id[n]);add(live[count],p->name[n]);add(art30[count],p->art[n]);
  kind[count]=p->sec-1;
 }
}
static void showPage31(int sec,Page31 *p){
 count=0;row=detail=select9=0;tab=sec?sec-1:0;
 home30=!sec;section30=sec;page30=sec?p->pg:0;
 memset(like,0,sizeof like);
 if(sec)append31(p);
 else{append31(lookupPage31(1,1,sort31));append31(lookupPage31(2,1,sort31));}
 if(!entries())tab=1;
 note[0]=0;busy29=0;pending31=0;rest31=now();
 if(sec){trace29("Catalog page",page30);trace29("Entries",count);}
 else trace29("Home entries",count);
}
static void pageUrl31(char *out,int sec,int pg,int order){
 char *p=num(add(out,"/desktop/1.2.2/?page=getItems&type="),sec);
 p=num(add(p,"&genre=0&sorting="),order);
 num(add(p,"&pagination="),pg);
}
static int syncPage31(int sec,int pg){
 char dest[160];pageUrl31(dest,sec,pg,sort31);
 int rc=request5(dest,0);if(rc)return rc;
 return parsePage31(response,sec,pg,sort31)?0:5;
}
static int refresh29(void){
 ++epoch31;pending31=0;busy29=1;wantedInfo31[0]=infoId31[0]=0;
 add(note,"Atualizando catálogo...");display5();
 // Use the same listings as the tabs. Never replace a working catalog
 // with an empty response. Force a live request on manual refresh.
 uint64_t start=now();
 int parallel=0;lateSeries31=0;
 if(worker31&&state31()==FREE31){
  char url[180];pageUrl31(add(url,"https://" SERVER),2,1,sort31);
  parallel=startJob31(PAGE31,url);
 }
 int a=syncPage31(1,1),b=5;
 if(parallel){
  // Bound the wait on a slow series listing. A late page can still enter
  // the page cache but cannot replace the film the user has opened.
  uint64_t deadline=now()+1600000;
  while(state31()==BUSY31&&now()<deadline)pause_ms(8);
  if(state31()==DONE31){
   if(!job31.status&&job31.length<sizeof response&&parsePage31((char*)job31.bytes,2,1,sort31))b=0;
   publish31(FREE31);
  }else{
   taskEpoch31=epoch31;lateSeries31=1;fetchSec31=2;fetchPg31=1;fetchSort31=sort31;
  }
 }else b=syncPage31(2,1);
 trace29("Listings ms",(int)((now()-start)/1000));
 if(!a||!b){
  for(int i=4;i<14;i++)if(pages31[i].sort==sort31)pages31[i].n=0;
  showPage31(0,NULL);
  if(lateSeries31)add(note,"Carregando séries...");else if(a||b)add(note,"Atualização parcial. Y tenta novamente.");
 }else{
  busy29=0;note[0]=0;
  if(!count&&!request5("/desktop/1.2.2/?page=home",0)&&!parse_titles()){
   section30=page30=tab=row=0;home30=1;if(!entries())tab=1;
   add(note,"Catálogo alternativo. Y tenta atualizar.");
  }else errnet(a);
 }
 display5();return count?0:5;
}
static void reload31(int order){
 if(!worker31||!count){sort31=order;refresh29();return;}
 ++epoch31;lateSeries31=0;pending31=0;refreshSort31=order;refreshStep31=1;refreshOk31=0;
 wantedInfo31[0]=infoId31[0]=0;
 add(note,"Atualizando catálogo em segundo plano...");
}
static void stopReload31(void){
 if(refreshStep31){refreshStep31=0;++epoch31;}
}
static void pageLoad30(int sec,int pg){
 stopReload31();
 pending31=0;
 if(!sec){
  if(lookupPage31(1,1,sort31)||lookupPage31(2,1,sort31))showPage31(0,NULL);
  else refresh29();
  return;
 }
 if(pg<1||pg>9999)return;
 Page31 *p=lookupPage31(sec,pg,sort31);
 if(p){pageHits31++;showPage31(sec,p);return;}
 if(!worker31){
  int rc=syncPage31(sec,pg);if(rc)errnet(rc);else showPage31(sec,lookupPage31(sec,pg,sort31));
  return;
 }
 pending31=sec;want31=pg;sorting31=sort31;
 num(add(note,"Carregando página "),pg);
}
static void cancelPage31(void){pending31=0;note[0]=0;}
static int finishJob31(void){
 if(!worker31||state31()!=DONE31)return 0;
 int repaint=0;
 if(job31.kind==COVER31){
  if(!job31.status){downloads31++;reuses31+=job31.reused;}
  storeCover31(coverKey31,job31.status);
  repaint=visible31(coverKey31);
 }else if(job31.kind==PAGE31&&taskEpoch31==epoch31){
  Page31 *p=NULL;
  if(!job31.status&&job31.length<sizeof response)
   p=parsePage31((char*)job31.bytes,fetchSec31,fetchPg31,fetchSort31);
  if(lateSeries31&&fetchSec31==2&&!refreshStep31){
   lateSeries31=0;
   if(home30&&!detail&&!pending31&&fetchSort31==sort31&&tab==0){
    if(p&&item30(1,0)<0){append31(p);note[0]=0;}
    else if(!p)add(note,"Séries indisponíveis. Y tenta novamente.");
    repaint=1;
   }
  }
  if(refreshStep31){
   if(p)refreshOk31++;
   if(++refreshStep31>2){
    refreshStep31=0;
    if(refreshOk31){
     sort31=refreshSort31;
     for(int i=4;i<14;i++)if(pages31[i].sort==sort31)pages31[i].n=0;
     showPage31(0,NULL);
     add(note,refreshOk31==2?"Catálogo atualizado.":"Atualização parcial. Y tenta novamente.");
    }else add(note,"Falha ao atualizar. Último catálogo mantido.");
    repaint=1;
   }
  }else if(pending31==fetchSec31&&want31==fetchPg31&&sorting31==fetchSort31&&!detail){
   if(p){sort31=fetchSort31;showPage31(fetchSec31,p);}
   else{cancelPage31();add(note,"Página indisponível. Tente outra página.");}
   repaint=1;
  }
 }else if(job31.kind==INFO31&&!job31.status&&job31.length<sizeof meta31&&taskEpoch31==epoch31){
  if(strstr((char*)job31.bytes,"data-more=")||strstr((char*)job31.bytes,"select-season")){
   memcpy(meta31,job31.bytes,job31.length+1);
   add(infoId31,wantedInfo31);infoAt31=now();
  }
 }
 publish31(FREE31);return repaint;
}
static int infoReady31(void){
 return count&&infoId31[0]&&!strcmp(infoId31,id5())&&now()-infoAt31<45000000;
}
static void workMenu31(void){
 if(!worker31||state31()!=FREE31||detail||!count)return;
 char url[200];taskEpoch31=epoch31;
 if(pending31||refreshStep31){
  fetchSec31=refreshStep31?refreshStep31:pending31;
  fetchPg31=refreshStep31?1:want31;
  fetchSort31=refreshStep31?refreshSort31:sorting31;
  pageUrl31(add(url,"https://" SERVER),fetchSec31,fetchPg31,fetchSort31);
  startJob31(PAGE31,url);return;
 }
 if(now()-rest31<85000)return;
 if(now()-rest31>480000&&!infoReady31()&&strcmp(wantedInfo31,id5())){
  add(wantedInfo31,id5());add(add(url,"https://" SERVER "/desktop/1.2.2/?page=viewItem&id="),id5());
  startJob31(INFO31,url);return;
 }
 int first=current();
 for(int k=-1;k<10;k++){
  int q=k<0?first:indexCard30(k/5,k%5);
  if(q<0||!art30[q][0]||coverSlot31(art30[q])>=0)continue;
  add(coverKey31,art30[q]);add(add(url,"https://image.tmdb.org/t/p/w342"),coverKey31);
  startJob31(COVER31,url);return;
 }

}
