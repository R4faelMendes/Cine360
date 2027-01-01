// Only the decoder touches the current and previous blocks. A third block
// belongs to the I/O worker until its DONE release. Keep the previous block
// available because interleaved AAC may trail the first video sample.
static unsigned char spare39[CHUNK] __attribute__((aligned(128)));
static unsigned char *previousData39=spare39;
static char file39[512];
static U previousStart39,previousSize39,planned39;
static U aheadHits39,backHits39,blocking39,wait39,failed39;

static void begin39(const char *url){
 previousStart39=previousSize39=0;planned39=~0u;add(file39,url);
 aheadHits39=backHits39=blocking39=wait39=failed39=0;
}
static void schedule39(void){
 if(!worker31||!loaded5||commandPending37())return;
 U next=offset5+loaded5;
 if(next>=media_length||(previousSize39&&next==previousStart39))return;
 U state=state31();
 if(state==BUSY31)return;
 if(state==DONE31){
  if(planned39==next&&job31.kind==RANGE39)return;
  publish31(FREE31);
 }
 job31.rangeStart39=next;job31.rangeTotal39=media_length;
 planned39=startJob31(RANGE39,file39)?next:~0u;
}
static int receive39(U want){
 if(!worker31||planned39!=want)return 0;
 uint64_t end=now()+8000000;
 while(state31()==BUSY31&&now()<end){
  if((keys()&0x2000)&&!commandPending37())return -1;
  pause_ms(2);
 }
 if(state31()!=DONE31)return 0;
 U size=media_length-want;if(size>CHUNK)size=CHUNK;
 int ok=job31.kind==RANGE39&&job31.rangeStart39==want&&job31.rangeTotal39==media_length&&
        !job31.status&&job31.http==206&&job31.length&&job31.length<=size&&!strcmp(job31.url,file39);
 if(ok){
  unsigned char *p=takeRange39(previousData39);
  previousData39=range_data;previousStart39=offset5;previousSize39=loaded5;
  range_data=p;offset5=want;loaded5=job31.length;trackGet37(job31.ms);aheadHits39++;
 }else failed39++;
 publish31(FREE31);planned39=~0u;return ok;
}
static int getBlock39(U at){
 U want=at-(at%CHUNK);uint64_t start=now();
 // Some CDNs cap a response below 2 MiB. Continue from their actual boundary.
 U boundary=offset5+loaded5;
 // A demuxer can skip interleaved bytes. Keep a matching in-flight block
 // even when the first sample begins a few bytes after the range boundary.
 if(at>=boundary&&at-boundary<CHUNK&&loaded5)want=boundary;
 if(at>=planned39&&at-planned39<CHUNK)want=planned39;
 publish33(&fetching37,1);
 int got=receive39(want);
 if(got>0&&at-want>=loaded5){want=at;got=0;}
 if(!got){
  // First read, seek, cold worker or failed prefetch. Keep the old bytes
  // intact until the synchronous response has been validated.
  unsigned char *tmp=previousData39;U old=offset5,oldSize=loaded5;
  previousData39=range_data;previousStart39=old;previousSize39=oldSize;
  range_data=tmp;offset5=want;loaded5=0;blocking39++;
  int r;
#ifdef CINE_HD_CHECK
  trace29("MP4 sync position",at);trace29("MP4 sync planned",planned39);
  if(!strcmp(file39,TEST_FILE39)){
   pause_ms(445);loaded5=media_length-want<CHUNK?media_length-want:CHUNK;
   memcpy(range_data,mp4Start39+want,loaded5);r=0;
  }else
#endif
  r=check();
  trackGet37((U)((now()-start)/1000));
  if(!r&&loaded5&&at-want>=loaded5){
   offset5=at;loaded5=0;blocking39++;r=check();
  }
  if(r||!loaded5){loaded5=0;got=-1;}else got=1;
 }
 publish33(&fetching37,0);
 wait39+=(U)((now()-start)/1000);
 return got>0;
}
static int remote_read(int64_t off,void *dst,size_t n){
 unsigned char *out=dst;
 if(off<0||(uint64_t)off>media_length||n>media_length-(U)off)return 1;
 while(n){
  U at=(U)off,part;unsigned char *p;
  if(at>=previousStart39&&at-previousStart39<previousSize39){
   U local=at-previousStart39;
   part=previousSize39-local;p=previousData39+local;backHits39++;
  }else{
   if(at<offset5||at-offset5>=loaded5){
    if(!getBlock39(at)||at<offset5||at-offset5>=loaded5)return 1;
   }
   U local=at-offset5;part=loaded5-local;p=range_data+local;
   schedule39();
  }
  if(part>n)part=(U)n;
  memcpy(out,p,part);out+=part;off+=part;n-=part;
 }
 return 0;
}
