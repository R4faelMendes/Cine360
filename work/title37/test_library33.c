#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>
typedef unsigned U;
#define CAP33 32768
static char ids[CAP33][12],live[CAP33][128],art30[CAP33][64];
static char title32[32];
static U kind[CAP33],count;
static int only32,row,tab;
static signed char have32[CAP33];
static int visible32(int i){return !only32||have32[i]==1;}
static unsigned digits(const char *s){return (unsigned)strtoul(s,NULL,10);}
static void add(char *p,const char *s){strcpy(p,s);}
static void copy5(char *out,char *p,int max,char stop){
 while(*p&&*p!=stop&&max-->1)*out++=*p++;
 *out=0;
}
#include "seeds32.h"
#include "library33.h"
#include "cadence33.h"
// Simulate the optional on-disk Upbolt metadata cache, including read-only storage.
static unsigned char disk[CAP33*16];
static U minute=14000,canOpen=1,confirmed;
static uint64_t now(void){return (uint64_t)minute*60000000;}
#define CreateFileA(a,b,c,d,e,f,g) canOpen
#define NtClose(h) ((void)(h))
#define NtReadFile(h,a,b,c,io,d,n,off) (memcpy(d,disk,n),io[1]=(U)(n), (void)(off),0)
#define trace29(s,n) ((void)(s),confirmed=(n))
#include "matches36.h"
int NtWriteFile(U h,U a,U b,U c,U *io,const void *data,U size,int64_t *off){
 assert(h==1&&!a&&!b&&!c&&*off>=0&&(uint64_t)*off+size<=sizeof disk);
 memcpy(disk+*off,data,size);io[1]=size;return 0;
}
static void testMatches36(void){
 U i=0;while(i<count&&have32[i])i++;assert(i<count);
 chosenSeason36[i]=7;saveMatch36(i,1);chosenSeason36[i]=0;
 memset(matches36,0,sizeof matches36);readMatches36();
 assert(confirmed==1&&have32[i]==1&&chosenSeason36[i]==7);
 have32[i]=0;minute+=4320;readMatches36();assert(!confirmed&&!have32[i]);
 saveMatch36(i,1);
 U location=i*sizeof(Match36);
 disk[location+5]^=1;readMatches36();assert(!confirmed&&!have32[i]);
 saveMatch36(i,1);saveMatch36(i,0);readMatches36();assert(!confirmed&&!have32[i]);
 saveMatch36(i,-1);readMatches36();assert(have32[i]==-1);
 have32[i]=0;minute+=1440;readMatches36();assert(!have32[i]);
 canOpen=0;saveMatch36(i,1);canOpen=1;readMatches36();assert(!confirmed&&!have32[i]);
 puts("OK: cache reopen, season, expiry, malformed record, removal and read-only storage");
}
int main(void){
 snapshotLoad33();assert(count>10000&&count<=CAP33);testMatches36();
 list33(0,3);assert((U)entries()==length33[0]&&sizes33[0]+sizes33[1]==count);
 printf("%u total, %u movies, %u series\n",count,sizes33[0],sizes33[1]);
 static unsigned char seen[CAP33];
 for(int t=0;t<2;t++){
  tab=t;
  for(row=0;row<entries();row++){
   int k=current();
   assert(k>=0&&(U)k<count&&!seen[k]&&kind[k]==(U)t);
   assert(ids[k][0]&&live[k][0]);
   seen[k]=1;
  }
  assert(item30(tab,row)==-1&&item30(tab,-1)==-1);
 }
 assert(addTitle33(0,ids[1],live[1],art30[1],0)==1);
 list33(1,3);assert(entries()>60);row=70;assert(current()>=70);
 only32=1;rebuild33(0);assert(entries()>=6);
 printf("%d Upbolt films ready, %d pending\n",entries(),remaining33());
 row=entries()-1;int i=nextCheck33();assert(i>=0);int prev=remaining33();
 addMatch33(i,1);assert(item30(tab,entries()-1)==i&&remaining33()==prev-1);
 only32=0;add(title32,"ARANHA");list33(3,3);assert(entries()>30);
 printf("%d matches for ARANHA\n",entries());
 char text[64];fold33(text,"Ação: Última Série");assert(!strcmp(text,"ACAOULTIMASERIE"));
 add(title32,"ZZZX88999888");list33(3,3);assert(entries()==0&&item30(tab,0)==-1);
 list33(2,283);assert(tab==1&&!entries());
 for(int j=0;j<100;j++)include33(tab,(U)j);
 assert(entries()==100);row=99;assert(current()==99);
 assert(instant33(60)==1000000&&instant33(60*60*60*3)==10800000000ULL);
 for(int j=0;j<60*60*60*3;j++){
  uint64_t us=instant33(j+1)-instant33(j);
  assert(us==16666||us==16667);
 }
 assert(phase33(20000,40000)==128&&phase33(0,1)==0&&phase33(10000,10000)==256);
 static U a[640*360],b[640*360],c[640*360];
 for(int j=0;j<640*360;j++)b[j]=0xFFFFFF;
 assert(cut33(a,b));compose33(c,a,b,128);
 for(int j=0;j<640*360;j++)assert(c[j]==0x7f7f7f);
 for(int w=0;w<=256;w++)assert(blend33(0xff0000,0x0000ff,w)==((255u*(256-w)>>8)<<16|(255u*w>>8)));
 puts("OK: reachability, filters, duplicate IDs, accents, 3 h clock, blend, cuts");
 // Capacity test only. No generated availability is linked into the XEX.
 only32=1;memset(have32,0,sizeof have32);
 assert(count>=20000);
 for(U j=0;j<20000;j++)assert(confirm36(digits(ids[j]),kind[j]));
 list33(0,3);assert(sizes33[0]+sizes33[1]==20000);
 for(int t=0;t<2;t++)for(U j=0;j<sizes33[t];j++)assert(item30(t,(int)j)>=0&&item30(t,(int)j)<20000);
 puts("OK: 20000 simulated matches in memory");
}
