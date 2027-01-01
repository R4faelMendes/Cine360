#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef unsigned U;
#include "later40.h"
#include "stick40.h"
#include "spinner40.h"
static Later40 simulated[2][2];
static int offline;
static int laterIO40(int write,U page,Later40 *data){
 assert(page<2&&laterStore40<2);
 if(offline)return 0;
 if(write)simulated[laterStore40][page]=*data;else *data=simulated[laterStore40][page];
 return 1;
}
static uint64_t time40;
static uint64_t now(void){return time40;}
static void add(char *d,const char *s){strcpy(d,s);}
static int source17(const char *s){return strncmp(s,"https://test.invalid/",21)?0:6;}
static int supported6(const char *s){return strstr(s,".m3u8")!=NULL;}
char list6[1024];static char providers[128][1][512];
static U firstOriginal35[128];
#define PREPARE40 9
static struct {int status;U length;char url[512];unsigned char bytes[512];} job31;
static int startJob31(int type,const char *s){assert(type==9);add(job31.url,s);return 1;}
static int upbolt17(char *p,char *tmp){add(tmp,p);return 1;}
#include "prepare40.h"
int main(void){
 loadLater40();assert(!later40.count);
 assert(toggleLater40(40)==1&&toggleLater40(4000000000u)==1);
 loadLater40();assert(later40.count==2&&inLater40(40)==1&&inLater40(4000000000u)==0);
 assert(toggleLater40(40)==1);loadLater40();assert(inLater40(40)<0&&later40.count==1);
 laterStore40=1;loadLater40();assert(!later40.count);
 assert(toggleLater40(99)==1);
 laterStore40=0;loadLater40();assert(inLater40(99)<0);
 simulated[0][later40.seq&1].check++;loadLater40();assert(later40.count==2);
 offline=1;assert(!toggleLater40(800));offline=0;loadLater40();assert(inLater40(800)<0);
 for(U i=2;i<LIMIT40;i++)assert(toggleLater40(i+20000)==1);
 assert(toggleLater40(10)==-1&&later40.count==LIMIT40);
 assert(toggleLater40(4000000000u)==1&&toggleLater40(45)==1);
 loadLater40();assert(later40.count==LIMIT40&&inLater40(45)==0);
 assert(!direction40(0,12500,4000)&&direction40(0,-32768,0)==4);
 assert(direction40(0,0,28000)==1&&direction40(0,0,-32000)==2);
 assert(direction40(0,17000,5000)==8&&direction40(8,12000,0)==8);
 assert(!direction40(8,8000,0)&&direction40(1,20000,18000)==1);
 assert(direction40(1,30000,-12000)==8);
 assert(phase40(0,-20)==0&&phase40(20,0)==64&&phase40(0,20)==128&&phase40(-20,0)==192);
 for(int r=10;r<=54;r++){
  U pixels=0;
  for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){
   U v=wheelPixel40(x,y,r,0);assert(v<=0xffffff);
   pixels+=v!=wheelPixel40(x,y,r,64);
  }
  assert(pixels>20);
 }
 char result[512];add(providers[0][0],"https://test.invalid/a");prepare40(0);assert(!*pending40);
 firstOriginal35[0]=1;prepare40(0);
 add((char*)job31.bytes,"https://test.invalid/movie.m3u8");job31.length=32;finishPrepare40();
 assert(!usePrepared40("other",result));assert(usePrepared40(providers[0][0],result));
 assert(!usePrepared40(providers[0][0],result));
 prepare40(0);finishPrepare40();time40=21000000;assert(!usePrepared40(providers[0][0],result));
 prepare40(0);add((char*)job31.bytes,"https://invalid.example/other.m3u8");finishPrepare40();
 assert(!usePrepared40(providers[0][0],result));
 puts("OK: isolated lists, reload, removal, damaged page, limit, stick, spinner, BR prefetch expiry and isolation");
}
