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
 add(playlist,primary);
 if(find5((char*)block6,"#EXT-X-STREAM-INF:")){
  char *size32=find5((char*)block6,"RESOLUTION=");
  if(size32){char *h=find5(size32,"x");if(h)trace29("First listed height",digits(h));}
  int n=variants8((char*)block6,primary);
  trace29("HLS variants",n);if(!n)return;
  trace29("Selected width",modes8[0].width);trace29("Selected height",modes8[0].height);
  for(int i=0;i<n;i++)trace29("Available height",modes8[i].height);
  add(playlist,modes8[0].uri);
  r=load6(playlist,2);event12("Probe rendition",r);if(r)return;
 }
 if(len6>=sizeof list6||!strstr((char*)block6,"#EXT-X-ENDLIST")||strstr((char*)block6,"#EXT-X-KEY")||strstr((char*)block6,"#EXT-X-MAP")||strstr((char*)block6,"#EXT-X-BYTERANGE")){trace29("Unsupported HLS",14);return;}
 int segments=0;char *p=(char*)block6;
 while(*p){
  char *line=line6(&p);
  if(!*line||*line=='#')continue;
  if(!segments&&!absolute6(first,line,playlist))return;
  segments++;
 }
 trace29("VOD segments",segments);
 if(!segments||target6(first,0))return;
 post=3;r=check();post=0;event12("Probe first HEAD",r);
}
static void probeApi29(void){
 trace29("Catalog count",count);
 if(!count)return;
 input29(0x1000);trace29("Opened film",detail);
 if(detail)input29(0x2000);
 input29(2);input29(0x1000);trace29("Series episodes",en);trace29("Series source",select9);
 if(detail)input29(0x2000);
 if(!request5("/desktop/1.2.2/?page=viewItem&id=66628422",0)){
  details5();log6("Probe Upbolt\r\n");inspectHls29(6);
 }
 if(!request5("/desktop/1.2.2/?page=getEpisodes&season=1&idItem=66630038",1)){
  parse_episodes();log6("Probe Upbolt series\r\n");if(en)inspectHls29(6);
 }
 log6("Probe complete\r\n");
}
