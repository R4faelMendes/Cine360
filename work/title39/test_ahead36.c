// Deterministic playback control test. One mailbox with simulated completion.
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
typedef unsigned U;
#define digits(s) ((U)atoi(s))
#define add strcpy
#define prefix6(s,p) (!strncmp(s,p,strlen(p)))
static char *find5(char *s,const char *p){char *q=strstr(s,p);return q?q+strlen(p):NULL;}
static char host6[155],path[601];
static int absolute6(char *d,const char *s,const char *base){
 if(strlen(s)>490)return 0;
 (void)base;
 if(prefix6(s,"https://"))strcpy(d,s);else {strcpy(d,"https://s.upbolt.to/");strcat(d,s);}
 return 1;
}
static void copy5(char *out,char *s,int size,char quote){while(*s&&*s!=quote&&--size)*out++=*s++;*out=0;}
#include "provider.h"
#include "seek30.h"
static void bar30(void){}
static char *line6(char **cur){
 char *p=*cur,*s=p;while(*p&&*p!='\n')p++;
 if(*p)*p++=0;*cur=p;return s;
}
#define CINE_APP31
#include "tube8.h"
static U stalls36,drops36,clockMiss36,pauses36,decoded33,changes36;
static uint64_t idle36;
static U acquire33(U *x){return *x;}
static int fast36,screen30=1;
static char list6[2048];
#include "io31.h"
Job31 job31;
static unsigned char backing31[1024],remote[2048],*block6=backing31;
static U len6;static int http12;
unsigned char *takeVideo31(unsigned char *p){(void)p;return remote;}
static U slowestGet37;
static int commandPending37(void){return 0;}
static int keys(void){return 0;}
static uint64_t now(void){return 0;}
static void pause_ms(int ms){(void)ms;assert(0);}
#include "prefetch31.h"
#include "ahead36.h"
static void complete(const void *s,U n){
 assert(state31()==BUSY31&&n<=sizeof remote);
 memcpy(remote,s,n);job31.bytes=remote;job31.status=0;job31.length=n;publish31(DONE31);
}
int main(void){
 worker31=1;
 char base[512]="https://s.upbolt.to/720.m3u8";
 char master[]="#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=1920x1080\n1080.m3u8\n#EXT-X-STREAM-INF:RESOLUTION=1280x720\n720.m3u8\n#EXT-X-STREAM-INF:RESOLUTION=854x480\n480.m3u8\n#EXT-X-STREAM-INF:RESOLUTION=640x360\nhttps://other.example/b.m3u8\n";
 int n=variants8(master,base);assert(n==3&&modes8[0].height==720&&modes8[1].height==480);
 strcpy(list6,"#EXTM3U\n#EXTINF:5,\n1.ts\n#EXTINF:6,\n2.ts\n#EXTINF:5,\n3.ts\n#EXT-X-ENDLIST\n");
 assert(index30(list6)==3);resetAhead36(base,3,0,n);
 char alt[]="#EXTM3U\n#EXTINF:5,\na.ts\n#EXTINF:6,\nb.ts\n#EXTINF:5,\nc.ts\n#EXT-X-ENDLIST\n";
 assert(aligned36(alt,strlen(alt),base));
 assert(!aligned36(alt,strlen(alt)-8,base));
 char *t=strstr(alt,"5,");*t='9';assert(!aligned36(alt,strlen(alt),base));*t='5';
 assert(!strcmp(segments30[0],"1.ts"));
 // Prefetch two segments. Their compressed bytes must not clobber the decoder's input.
 end36=3;pump36();assert(strstr(job31.url,"2.ts"));
 unsigned char seg[188]={71,99};block6[1]=42;complete(seg,188);pump36();
 assert(state31()==BUSY31&&strstr(job31.url,"3.ts")&&block6[1]==42);
 assert(restore35(1)&&block6[1]==99);complete(seg,188);pump36();
 assert(readAhead31("https://s.upbolt.to/3.ts")==1);clearRecent35();
 Pressure36 a=pressure36();pauses36++;decoded33+=100;
 adjust36(a,5000,0,8000);assert(request36==-1);
 a=pressure36();stalls36++;decoded33+=120;adjust36(a,5000,25,5200);
 assert(request36==1&&fast36);
 pump36();assert(strstr(job31.url,"480.m3u8"));
 complete(alt,strlen(alt));pump36();
 assert(swap36==1&&strstr(job31.url,"b.ts"));
 assert(!readyToSwitch36(1));complete(seg,188);
 assert(!readyToSwitch36(0)&&readyToSwitch36(1));commit36();
 assert(mode36==1&&changes36==1&&!strcmp(segments30[1],"b.ts")&&strstr(base,"480.m3u8"));
 assert(total30==16000&&starts30[1]==5000);
 for(int i=0;i<3;i++){a=pressure36();decoded33+=120;adjust36(a,5000,0,800);}
 assert(request36==-1);
 resetAhead36(base,3,0,n);
 for(int i=0;i<3;i++){a=pressure36();decoded33+=120;adjust36(a,5000,0,800);}
 assert(request36==2);
 resetAhead36(base,3,0,n);a=pressure36();decoded33+=120;drops36+=17;adjust36(a,5000,0,4100);
 assert(request36==1);
 swap36=1;hasVideo31=1;job31.status=14;assert(!readyToSwitch36(1)&&swap36==-1&&state31()==FREE31);
 resetAhead36(base,3,0,n);
 speed37=4900;a=pressure36();decoded33+=100;adjust36(a,5000,0,800);
 assert(request36==1&&!fast36);
 strcpy(list6,"#EXTM3U\n#EXTINF:3,\n1.ts\n#EXTINF:3,\n2.ts\n#EXTINF:3,\n3.ts\n#EXTINF:3,\n4.ts\n#EXTINF:3,\n5.ts\n");
 assert(index30(list6)==5);
 resetAhead36(base,5,0,n);end36=5;playing36=0;
 job31.ms=600;clearRecent35();pump36();
 for(int i=1;i<4;i++){
  assert(state31()==BUSY31&&strstr(job31.url,segments30[i]));complete(seg,188);
  pump36();assert(lookupSegment35(i));
 }
 assert(speed37==600&&state31()==BUSY31&&strstr(job31.url,"5.ts"));
 complete(seg,188);publish31(FREE31);clearRecent35();
 strcpy(list6,"#EXTM3U\n#EXTINF:3,\n1.ts\n#EXTINF:3,\n2.ts\n#EXTINF:3,\n3.ts\n#EXTINF:3,\n4.ts\n#EXTINF:3,\n5.ts\n#EXTINF:3,\n6.ts\n#EXTINF:3,\n7.ts\n");
 assert(index30(list6)==7);resetAhead36(base,7,0,n);end36=7;pump36();
 for(int i=1;i<=4;i++){assert(state31()==BUSY31);complete(seg,188);pump36();assert(lookupSegment35(i));}
 assert(state31()==BUSY31&&strstr(job31.url,"6.ts"));clearRecent35();
 puts("OK: Upbolt only, bounded prefetch, pause, adaptive down/up, network pressure, timeline safety");
}
