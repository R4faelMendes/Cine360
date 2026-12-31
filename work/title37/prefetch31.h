// Work is never queued behind another job. Stale results are discarded.
// A segment hit only switches ownership of two aligned payload buffers.
#include "recent35.h"
static int worker31,hasVideo31;
static U hits31,miss31,speed37;
static void trackGet37(U ms){
 if(ms>slowestGet37)slowestGet37=ms;
 if(ms>speed37)speed37=ms;
}
static int startJob31(int kind,const char *url){
 if(!worker31||state31()!=FREE31||strlen(url)>=sizeof job31.url)return 0;
 job31.kind=kind;job31.width=CARD_W31;
 add(job31.url,url);publish31(BUSY31);return 1;
}
static int readAhead31(const char *url){
 if(!worker31||!hasVideo31||job31.kind!=VIDEO31||strcmp(job31.url,url))return 0;
 uint64_t limit=now()+8000000;
 while(state31()==BUSY31&&now()<limit){
  if(commandPending37())return -2;
  if(keys()&0x2000)return -1;
  pause_ms(2);
 }
 if(state31()!=DONE31)return 0;
 int ok=!job31.status&&job31.length&&job31.length<=sizeof backing31-64;
 if(ok){
  trackGet37(job31.ms);
  block6=takeVideo31(block6);len6=job31.length;http12=job31.http;hits31++;
 }
 publish31(FREE31);hasVideo31=0;
 return ok;
}
static void queueVideo31(const char *base,const char *line){
 if(!worker31)return;
 char url[512];if(!absolute6(url,line,base))return;
#ifndef CINE_STREAM_CHECK
 if(source17(url)!=6)return;
#endif
 if(hasVideo31&&job31.kind==VIDEO31&&!strcmp(url,job31.url)&&state31()!=FREE31)return;
 if(state31()==DONE31)publish31(FREE31);
 if(state31()!=FREE31)return;
 hasVideo31=startJob31(VIDEO31,url);
}
