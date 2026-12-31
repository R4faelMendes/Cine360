// Host-only. Two independent stores, never the user's history.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef unsigned U;
#include "history37.h"
static History37 stores[2][2];
static int readonly;
static int historyIO37(int write,U page,History37 *data){
 assert(page<2&&historyStore37<2);
 if(write){
  if(readonly)return 0;
  stores[historyStore37][page]=*data;
 }else *data=stores[historyStore37][page];
 return 1;
}
int main(void){
 loadHistory37();assert(!history37.count);
 assert(!record37(0,0,0,0,0));
 assert(record37(41,0,0,59000,60000));
 assert(record37(99,3,8,7000,20000));assert(record37(99,3,9,10000,20000));
 assert(record37(99,3,8,8000,20000));
 loadHistory37();assert(history37.count==3);
 assert(completed37(played37(41,0,0,0))&&!resumePoint37(played37(41,0,0,0)));
 assert(played37(99,0,0,1)->episode==8);
 assert(resumePoint37(played37(99,3,9,0))==10000);
 assert(resumePoint37(played37(99,3,8,0))==8000);
 assert(!played37(99,2,8,0)&&!played37(18,0,0,1));
 historyStore37=1;loadHistory37();assert(history37.count==0);
 assert(record37(17,0,0,1,1000));assert(!resumePoint37(played37(17,0,0,0)));
 historyStore37=0;loadHistory37();assert(!played37(17,0,0,1));
 stores[0][history37.seq&1].check^=1;loadHistory37();
 assert(resumePoint37(played37(99,3,8,0))==7000);
 readonly=1;assert(!record37(18,0,0,8100,9000));assert(played37(18,0,0,0));
 readonly=0;loadHistory37();assert(!played37(18,0,0,0));
 for(int i=0;i<MAX_WATCH37+1;i++)assert(record37(i+100,0,0,12000,30000));
 loadHistory37();assert(history37.count==MAX_WATCH37&&!played37(100,0,0,0));
 assert(played37(MAX_WATCH37+100,0,0,0));
 puts("OK: separate devices, recent order, resume, completion, episodes, read-only, damaged page, limit");
}
