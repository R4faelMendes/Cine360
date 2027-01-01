// Non-shipping smoke test: visit real catalog entries and inspect playlist
// metadata. Never log signed URLs or download movie bodies.
static void inspectHls29(int id){
 char primary[512],playlist[512],first[512]={0};
 const char *url=NULL;
 for(int i=0;i<MAX_BR17&&providers[0][i][0];i++)
  if(source17(providers[0][i])==id){url=providers[0][i];break;}
 if(!url){trace29("No requested provider",id);return;}
 int r=source10(url,primary);event12("Probe source",r);
 if(r||!*primary)return;
 r=load6(primary,2);event12("Probe master",r);
 if(r||!prefix6((char*)block6,"#EXTM3U"))return;
 int variants=0;add(playlist,primary);
 if(find5((char*)block6,"#EXT-X-STREAM-INF:")){
  char *size32=find5((char*)block6,"RESOLUTION=");
  if(size32){char *h=find5(size32,"x");if(h)trace29("First listed height",digits(h));}
  int n=variants=variants8((char*)block6,primary);
  trace29("HLS variants",n);if(!n)return;
  trace29("Selected width",modes8[0].width);trace29("Selected height",modes8[0].height);
  for(int i=0;i<n;i++)trace29("Available height",modes8[i].height);
  add(playlist,modes8[0].uri);
  r=load6(playlist,2);event12("Probe rendition",r);if(r)return;
 }
 if(len6>=sizeof list6||!strstr((char*)block6,"#EXT-X-ENDLIST")||strstr((char*)block6,"#EXT-X-KEY")||strstr((char*)block6,"#EXT-X-MAP")||strstr((char*)block6,"#EXT-X-BYTERANGE")){trace29("Unsupported HLS",14);return;}
 memcpy(list6,block6,len6);list6[len6]=0;
 int segments=0;char *p=(char*)block6;
 while(*p){
  char *line=line6(&p);
  if(!*line||*line=='#')continue;
  if(!segments&&!absolute6(first,line,playlist))return;
  segments++;
 }
 trace29("VOD segments",segments);
 if(!segments||source17(first)!=6||target6(first,0))return;
 post=3;r=check();post=0;event12("Probe first HEAD",r);
 count36=index30(list6);
 if(variants>1&&count36==segments){
  int other=1;
  while(other<variants&&area36(other)>area36(0))other++;
  if(other<variants){
   int rc=load6(modes8[other].uri,2);
   trace29("Lower height",modes8[other].height);
   trace29("Compatible timeline",!rc&&aligned36((char*)block6,len6,modes8[other].uri));
  }
 }
 total30=0;
}
// Public metadata probes only. No redirects, cookies, execution of page
// scripts or interaction with verification pages. Do not expose title IDs
// from a directory as playable media.
static void checkWeb40(void){
 int r=load6("https://universefilmes.com/filme/a-creche-do-papai-yyz547e/",2);
 event12("Universe page",r);
 if(!r){
  char *s=(char*)block6;
  trace29("Universe embeds",!!strstr(s,"superflixapi.today/filme/"));
  trace29("Universe direct markers",!!(strstr(s,".m3u8")||strstr(s,".mp4")));
 }
 r=load6("https://superflixapi.today/filme/tt0317303",2);
 event12("Universe player",r);
 if(!r){
  char *s=(char*)block6;
  trace29("Browser verification",!!(strstr(s,"challenges.cloudflare.com")||strstr(s,"Verifica")));
  trace29("Player direct markers",!!(strstr(s,".m3u8")||strstr(s,".mp4")));
 }
 r=load6("https://www.redecanais.am/mapafilmes.html",2);
 event12("RedeCanais catalog",r);
 if(!r){
  char *s=(char*)block6;
  unsigned n=0;while((s=find5(s,"-dublado_")))n++;
  trace29("RedeCanais listing bytes",len6);
  trace29("RedeCanais dubbed markers",n);
  if(n){
   r=load6("https://www.redecanais.am/oppenheimer-2023-dublado_bc275d5e1.html",2);
   event12("RedeCanais film page",r);
   if(!r){
    char *body=(char*)block6;
    trace29("RedeCanais browser player",!!(strstr(body,"<iframe")||strstr(body,"<IFRAME")));
    trace29("RedeCanais direct markers",!!(strstr(body,".m3u8")||strstr(body,".mp4")));
    trace29("RedeCanais Upbolt markers",!!strstr(body,"upbolt.to/"));
    // Inspect only same-origin public embeds. Do not send credentials or
    // forward any page-supplied headers or follow external advertisers.
    char *it=body;char chosen[2][512]={{0}};int countFrames40=0;
    while((it=find5(it,"<iframe"))&&countFrames40<12){
     char *end=strchr(it,'>');if(!end)break;
     char *src=find5(it,"src=");if(!src||src>=end||(*src!=34&&*src!=39))continue;
     char *stop=strchr(src+1,*src);if(!stop||stop>end||stop-src>400)continue;
     char href[406];copy5(href,src+1,sizeof href,*src);
     countFrames40++;
     char url[512];
     if(!absolute6(url,href,"https://www.redecanais.am/")||!prefix6(url,"https://www.redecanais.am/"))continue;
     if(strstr(url,".."))continue;
     if(prefix6(url,"https://www.redecanais.am/embed.php?"))add(chosen[0],url);
     if(prefix6(url,"https://www.redecanais.am/x/v/"))add(chosen[1],url);
    }
    trace29("RedeCanais embed count",countFrames40);
    for(unsigned frame=0;frame<2;frame++)if(*chosen[frame]){
     r=load6(chosen[frame],2);event12(frame?"RedeCanais video page":"RedeCanais public player",r);
     if(http12==403||http12==429)break;
     if(!r){
      char *src=(char*)block6;
      trace29("RedeCanais public player bytes",len6);
      trace29("RC mp4",!!strstr(src,".mp4"));trace29("RC hls",!!strstr(src,".m3u8"));
      trace29("RC source",!!strstr(src,"<source "));trace29("RC video",!!strstr(src,"<video "));
      trace29("RC html frame",!!strstr(src,"<iframe"));trace29("RC verification",!!strstr(src,"challenges.cloudflare.com"));
     }
    }
   }
  }
 }
}
static void probeApi29(void){
 openList33(0,3);input29(0x8000);input29(0x4000);
 trace29("Documentary cards",entries());
 if(entries()&&doc39[current()]){
  const Public39 *d=doc39[current()];
  if(camMedia39(d->media)&&!target6(d->media,0)){
   post=3;int rc=check();event12("TV Camara HEAD",rc);post=0;
  }
  input29(0x1000);trace29("TV Camara detail",detail&&playable35(0));
  uint64_t t39=now()+9000000;
  while(worker31&&coverSlot31(art30[current()])<0&&now()<t39){workMenu31();pause_ms(12);finishJob31();}
  int slot=coverSlot31(art30[current()]);trace29("TV Camara art",slot>=0&&covers31[slot].valid);
  input29(0x4000);trace29("Saved via X",inLater40(digits(id5()))>=0);
  display5();capture28();
  note[0]=0;opening40=1;spins40=0;display5();capture28();startWait40();pause_ms(420);endWait40();
  trace29("Opening spinner updates",spins40);opening40=0;
  input29(0x4000);trace29("Removed via X",inLater40(digits(id5()))<0);
  input29(0x2000);
  row=entries()-1;
  d=doc39[current()];
  if(d&&minas39(d->media)&&!target6(d->media,0)){
   post=3;int rc=check();event12("TV Assembleia HEAD",rc);post=0;
   input29(0x1000);trace29("TV Assembleia detail",detail&&playable35(0));
   t39=now()+9000000;
   while(worker31&&coverSlot31(art30[current()])<0&&now()<t39){workMenu31();pause_ms(12);finishJob31();}
   slot=coverSlot31(art30[current()]);trace29("TV Assembleia art",slot>=0&&covers31[slot].valid);
   input29(0x2000);
  }
  for(row=0;row<entries();row++)if(kind[current()]&&doc39[current()]){
   input29(0x1000);int ok=sn==1&&en>0&&playable35(ee);
   if(en>1){ee=0;input29(8);ok&=ee==1;}
   trace29("TV series episodes",en);trace29("TV episode selection",ok&&camMedia39(docPart40[ee]->media));
   input29(0x2000);break;
  }
  row=0;t39=now()+13500000;
  while(worker31&&shown31()<2*COLUMNS35&&now()<t39){workMenu31();pause_ms(12);finishJob31();}
  trace29("Doc covers",shown31());display5();capture28();
 }
 openList33(0,3);
 {
  char url[512];
  for(int j=0;j<2;j++){
   int rc=mix38(j?32783:93224,url);
   trace29(j?"MixDrop series":"MixDrop film",rc);
   if(!rc&&*url&&!target6(url,0)){
    post=3;rc=check();event12("MixDrop HEAD",rc);post=0;
    trace29("MixDrop bytes",!!(strstr(response,"Accept-Ranges: bytes")||strstr(response,"accept-ranges: bytes")));
   }
  }
  trace29("NetMirror page",netPage38("/title/3455484483804217816-panchayat-2020"));
  trace29("NetMirror series",net38("/title/3455484483804217816-panchayat-2020",1,1,url));
  playPath38[0]=0;
 }
 trace29("Catalog count",count);trace29("PT movies",sizes33[0]);trace29("PT series",sizes33[1]);
 if(!count)return;
 uint64_t until=now()+12000000;
 while(worker31&&shown31()<2*COLUMNS35&&now()<until){workMenu31();pause_ms(10);finishJob31();}

 input29(0x1000);trace29("Opened film",detail);
 if(detail&&firstOriginal35[0]){
  until=now()+6000000;
  while(worker31&&!*resolved40&&now()<until){workMenu31();pause_ms(10);finishJob31();}
  char file[512];
  trace29("Prepared BR usable",usePrepared40(providers[0][0],file));
 }
 if(detail)input29(0x2000);
 input29(2);input29(0x1000);trace29("Series episodes",en);trace29("Series source",select9);
 if(en>1){
  until=now()+5000000;
  while(worker31&&strcmp(art30[current()],largeKey35)&&now()<until){workMenu31();pause_ms(10);finishJob31();}
  trace29("Detailed poster",!strcmp(art30[current()],largeKey35));
  input29(8);trace29("Next episode",epnum[ee]);display5();capture28();
  input29(4);trace29("Previous episode",epnum[ee]);
  input29(0x20000);trace29("Jump 5",epnum[ee]);
 }
 if(detail)input29(0x2000);
 if(!request5("/desktop/1.2.2/?page=viewItem&id=66628422",0)){
  details5();log6("Probe Upbolt\r\n");inspectHls29(6);
 }
 if(!request5("/desktop/1.2.2/?page=getEpisodes&season=1&idItem=66630038",1)){
  parse_episodes();log6("Probe Upbolt series\r\n");if(en)inspectHls29(6);
 }
 if(!request5("/desktop/1.2.2/?page=viewItem&id=66630113",0)){
  details5();log6("Probe Upbolt Alpha\r\n");trace29("BR links Alpha",firstOriginal35[0]);trace29("Original Alpha",hasOriginal35(0));inspectHls29(6);
 }
 if(!request5("/desktop/1.2.2/?page=viewItem&id=66630148",0)){
  details5();log6("Probe Upbolt Mike\r\n");trace29("BR links Mike",firstOriginal35[0]);trace29("Original Mike",hasOriginal35(0));inspectHls29(6);
 }
 openList33(2,3);
 for(int j=0;j<entries();j++){
  const Extra38 *x=lookup38[item30(tab,j)];
  if(!x||x->pob!=32782)continue;
  row=j;open5();trace29("Sugar seasons",sn);trace29("Sugar episodes",en);
  trace29("Sugar MixDrop match",sn&&en&&epP38[0]==32783);
  for(unsigned k=0;k<sn;k++)if(seasons[k]==2){
   ss=(int)k;geteps();trace29("Sugar season 2",en&&epP38[0]==71703);break;
  }
  detail=0;break;
 }
 openList33(0,3);
 checkWeb40();
 log6("Probe complete\r\n");
}
