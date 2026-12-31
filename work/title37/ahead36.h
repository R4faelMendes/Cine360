// Called only by the decoding thread. The network thread owns the mailbox
// between BUSY and DONE. A seek can replace the plan, never an in-flight buffer.
typedef struct {U stalls,drops,late,pauses,frames;uint64_t idle;} Pressure36;
static Pressure36 pressure36(void){
 return (Pressure36){acquire33(&stalls36),acquire33(&drops36),acquire33(&clockMiss36),
                     acquire33(&pauses36),decoded33,idle36};
}
static int playing36,end36,count36,mode36,options36,request36,swap36,disabled36;
static U good36,ceiling36;
static char *base36,altText36[sizeof list6],*altLines36[8192];
static void resetAhead36(char *base,int n,int mode,int options){
 base36=base;count36=n;options36=options;mode36=mode;
 playing36=end36=good36=disabled36=fast36=0;ceiling36=1920*1080;
 request36=swap36=-1;hasVideo31=0;speed37=0;
}
static U area36(int i){return modes8[i].width*modes8[i].height;}
// Avoid oscillation. A rendition which actually starved is not retried in
// the same session. Upgrade only after several segments with spare CPU.
static void adjust36(Pressure36 a,U duration,U network,U elapsed){
 if(mode36<0||duration<500||request36>=0||swap36>=0||!worker31)return;
 Pressure36 b=pressure36();
 if(a.pauses!=b.pauses||a.frames==b.frames)return;
 U idle=(U)((b.idle-a.idle)/1000),cost=elapsed>idle?elapsed-idle:0;
 U drops=b.drops-a.drops,frames=b.frames-a.frames;
 int netSlow=speed37>duration*9/10;
 int slow=netSlow||b.stalls>a.stalls||(drops>=3&&drops*16>frames)||network>300||
          b.late-a.late>duration/200||cost>duration*95/100;
 U here=area36(mode36);if(!here)return;
 if(slow){
  ceiling36=here-1;good36=0;
  if(!netSlow&&network<=300)fast36=1;
 }else{
  if(network>25||speed37>duration/2||cost>duration/2){good36=0;return;}
  if(++good36<3||!screen30)return;
  good36=0;
 }
 int best=-1;
 for(int i=0;i<options36;i++){
  U size=area36(i);
  if(!size||size>ceiling36||i==mode36||(disabled36&(1<<i)))continue;
  if(slow){
   if(size<here&&(best<0||size>area36(best)))best=i;
  }else if(size>here&&(best<0||size<area36(best))&&
           (uint64_t)cost*size*10<(uint64_t)duration*here*7)best=i;
 }
 request36=best;
}
// Parse into separate storage. Preserve the existing clock, chapters and
// playlist on any discrepancy. Never mix differently segmented encodes.
static int aligned36(const char *s,U len,const char *base){
 if(!len||len>=sizeof altText36||memchr(s,0,len))return 0;
 memcpy(altText36,s,len);altText36[len]=0;
 if(!prefix6(altText36,"#EXTM3U")||!strstr(altText36,"#EXT-X-ENDLIST")||
    strstr(altText36,"#EXT-X-KEY")||strstr(altText36,"#EXT-X-MAP")||
    strstr(altText36,"#EXT-X-BYTERANGE")||strstr(altText36,"#EXT-X-DISCONTINUITY"))return 0;
 char *p=altText36,url[512];U at=0,ms=0;int n=0;
 while(*p){
  char *line=line6(&p);
  if(prefix6(line,"#EXTINF:")){
   if(ms)return 0;
   ms=duration36(line);if(!ms||ms>3600999)return 0;
  }else if(*line&&*line!='#'){
   if(!ms||n>=count36||!absolute6(url,line,base)||source17(url)!=6)return 0;
   altLines36[n++]=line;at+=ms;ms=0;
   if(at>starts30[n]+100||at+100<starts30[n])return 0;
  }
 }
 return !ms&&n==count36;
}
static void commit36(void){
 // Move text and rebase pointers before reusing the scratch buffer.
 char *last=altLines36[count36-1];
 memcpy(list6,altText36,(size_t)(last-altText36)+strlen(last)+1);
 for(int i=0;i<count36;i++)segments30[i]=list6+(altLines36[i]-altText36);
 mode36=swap36;swap36=-1;add(base36,modes8[mode36].uri);
 clearRecent35();changes36++;good36=0;
}
// Never abandon a usable segment to block on a quality change. If a
// download missed this boundary, keep the current rendition and try the
// following boundary. A failed alternate is retired for this session.
static int readyToSwitch36(int at){
 if(swap36<0||!hasVideo31||state31()!=DONE31||job31.kind!=VIDEO31)return 0;
 char url[512];
 if(!absolute6(url,altLines36[at],modes8[swap36].uri)||strcmp(url,job31.url))return 0;
 if(job31.status||!job31.length||job31.length>sizeof backing31-64||
    job31.length%188||job31.bytes[0]!=71){
  disabled36|=1<<swap36;swap36=-1;hasVideo31=0;publish31(FREE31);return 0;
 }
 return 1;
}
static void pump36(void){
 if(!worker31||playing36+1>=end36||state31()==BUSY31)return;
 int first=playing36+1;
 if(request36>=0){
  const char *alt=modes8[request36].uri;
  if(state31()==DONE31&&hasVideo31&&job31.kind==VIDEO31&&!strcmp(job31.url,alt)){
   if(!job31.status&&aligned36((char*)job31.bytes,job31.length,alt))swap36=request36;
   else disabled36|=1<<request36;
   hasVideo31=0;publish31(FREE31);request36=-1;
  }else{
   if(state31()==DONE31)publish31(FREE31);
   hasVideo31=startJob31(VIDEO31,alt);return;
  }
 }
 if(swap36>=0){
  queueVideo31(modes8[swap36].uri,altLines36[first]);return;
 }
 // Allow a ten-second jump on short playlists without evicting an
 // immediately needed segment. One more payload stays in the mailbox.
 int last=first+2;
 if(starts30[first]-starts30[playing36]<4000)last++;
 if(last>=end36)last=end36-1;
 int pending=first;
 while(pending<=last&&lookupSegment35(pending))pending++;
 if(pending>last)return;
 if(pending<last&&state31()==DONE31&&hasVideo31&&job31.kind==VIDEO31&&!job31.status){
  char url[512];
  if(absolute6(url,segments30[pending],base36)&&!strcmp(url,job31.url)){
   U protected=job31.length;
   for(int j=playing36;j<pending;j++){
    Segment35 *q=lookupSegment35(j);
    if(q)protected+=q->size;
   }
   if(protected>MAX_BYTES35)return;
   trackGet37(job31.ms);
   retainData36(pending,job31.bytes,job31.length);
   if(!lookupSegment35(pending))return;
   publish31(FREE31);hasVideo31=0;pending++;
   while(pending<=last&&lookupSegment35(pending))pending++;
   if(pending>last)return;
  }
 }
 queueVideo31(base36,segments30[pending]);
}
