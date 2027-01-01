// Deterministic byte-range playback. Each completed worker job is synthetic.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef unsigned U;
#include "io31.h"
Job31 job31;
#define CHUNK 2097152u
static unsigned char mainBuf[CHUNK],ioBuf[CHUNK],*range_data=mainBuf,*io=ioBuf;
static U offset5,loaded5,media_length=CHUNK*20+12,fetching37;
static int worker31=1,cancel,pressed;
static uint64_t clock39;
static void fill(U start,unsigned char *p,U n){
 while(n){
  U part=CHUNK-start%CHUNK;if(part>n)part=n;
  memset(p,(int)(start/CHUNK+1),part);
  p+=part;start+=part;n-=part;
 }
}
static unsigned char *fakeSwap(unsigned char *next){
 unsigned char *p=io;io=next;return p;
}
unsigned char *takeRange39(unsigned char *next){return fakeSwap(next);}
static void publish33(U *p,U n){*p=n;}
static void add(char *d,const char *s){strcpy(d,s);}
static void trackGet37(U ms){(void)ms;}
static int commandPending37(void){return cancel;}
static int keys(void){return pressed;}
static int startJob31(int kind,const char *s){
 assert(state31()==FREE31&&kind==RANGE39);
 job31.kind=kind;add(job31.url,s);publish31(BUSY31);return 1;
}
static void complete(int code){
 assert(state31()==BUSY31);
 job31.ms=445;job31.status=code;job31.http=code?503:206;
 U at=job31.rangeStart39;
 job31.length=media_length-at;if(job31.length>CHUNK)job31.length=CHUNK;
 if(!code)fill(at,io,job31.length);
 publish31(DONE31);
}
static uint64_t now(void){return clock39;}
static void pause_ms(int n){clock39+=n*1000;complete(0);}
static int check(void){
 assert(fetching37);clock39+=445000;
 loaded5=media_length-offset5;if(loaded5>CHUNK)loaded5=CHUNK;
 fill(offset5,range_data,loaded5);return 0;
}
#include "rangecache39.h"
static void byte(U pos){
 unsigned char c=0;int rc=remote_read(pos,&c,1);
 assert(!rc&&c==pos/CHUNK+1&&!fetching37);
 assert(previousData39!=io&&io!=range_data&&range_data!=previousData39);
}
int main(void){
 begin39("https://cdn.example/test.mp4");loaded5=CHUNK;fill(0,range_data,CHUNK);
 schedule39();
 for(U i=0;i<10;i++){
  byte(i*CHUNK+CHUNK-32);complete(0);
  byte((i+1)*CHUNK+4);byte((i+1)*CHUNK-12);byte((i+1)*CHUNK+68);
 }
 printf("MP4 10 boundaries: prefetch %u, previous %u, blocking %u\n",aheadHits39,backHits39,blocking39);
 assert(aheadHits39==10&&backHits39==10&&!blocking39&&!wait39);
 // Stale completion on seek, failed speculative fetch, delayed completion.
 complete(0);byte(CHUNK*14+9);assert(blocking39==1&&job31.rangeStart39==CHUNK*15);
 complete(18);byte(CHUNK*15+8);assert(failed39==1&&blocking39==2);
 byte(CHUNK*16+31);assert(aheadHits39==11&&wait39==892);
 complete(0);byte(19*CHUNK+109);complete(0);
 unsigned char out[24]={0};assert(!remote_read(20*CHUNK-12,out,24));
 for(int i=0;i<24;i++)assert(out[i]==(i<12?20:21));
 assert(remote_read(-1,out,1)&&remote_read(media_length,out,1)&&remote_read(media_length-12,out,19));
 assert(state31()==FREE31);
 worker31=0;byte(99);byte(20*CHUNK+1);assert(blocking39==4);
 worker31=1;byte(5*CHUNK+9);pressed=0x2000;assert(remote_read(6*CHUNK,out,1));assert(!fetching37);
 complete(0);pressed=0;byte(6*CHUNK);
 // A new title must not reuse a previous file's bytes.
 complete(0);begin39("https://cdn.example/other.mp4");
 offset5=0;loaded5=CHUNK;fill(0,range_data,CHUNK);
 byte(7*CHUNK+10);assert(blocking39==1&&!aheadHits39&&!backHits39);
 complete(0);job31.length=CHUNK/2;
 byte(8*CHUNK+8);assert(loaded5==CHUNK/2&&job31.rangeStart39==8*CHUNK+CHUNK/2);
 complete(0);byte(8*CHUNK+CHUNK/2);
 complete(0);publish31(FREE31);begin39("https://cdn.example/window.mp4");
 offset5=0;loaded5=CHUNK/2;fill(0,range_data,loaded5);schedule39();
 for(U j=0;j<4;j++){
  U boundary=CHUNK/2+j*CHUNK;assert(job31.rangeStart39==boundary);
  complete(0);byte(boundary+600);byte(boundary-4);
 }
 assert(aheadHits39==4&&!blocking39&&backHits39==4);
 complete(0);job31.length=1024;byte(4*CHUNK+CHUNK/2+4096);
 assert(blocking39==1);
 puts("OK: unaligned startup window and gaps between audio and video samples");
 puts("OK: interleaved audio, seek, delayed and short reads, tail, cancel, isolation, worker offline");
}
