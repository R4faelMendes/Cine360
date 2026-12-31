// Portable tests of the console driver. No MMIO is accessed on the host.
#define SIM28
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef unsigned U;
static volatile U regs28[0x2000];
static int fail_at,allocations,alive,running,overlay,stalled,allow_lut,swaps;
static void drain28(void){
 if(regs28[0x1928]==1&&allow_lut)regs28[0x1928]=2;
 regs28[0x183b]=0;
}
static void log6(const char *s){(void)s;}
static void pause_ms(int n){assert(n>0);}
static void *MmAllocatePhysicalMemoryEx(U a,U n,U flags,U min,U max,U align){
 assert(!a&&n&&n%65536==0&&(flags&4)&&min==0&&max==0x1fffffff&&align==65536);
 if(++allocations==fail_at)return NULL;
 U *p=calloc(1,n+16);assert(p);*p=n;p[1]=allocations<<24;p[2+n/4]=0xdeadbeef;
 alive++;return p+2;
}
static void MmFreePhysicalMemory(U a,void *q){
 U *p=(U *)q-2;assert(!a&&!running&&p[2+p[0]/4]==0xdeadbeef);alive--;free(p);
}
static U MmGetPhysicalAddress(const void *p){return (uintptr_t)p==0xe1000000?0x800000:((const U *)p)[-1];}
static U VdInitializeEngines(U f,void (*cb)(void *),void *c,const U *a,const U *b){
 assert(f==0x4f810000&&cb&&!c&&!a&&!b&&!running);running=1;return 1;
}
static void VdShutdownEngines(void){assert(running&&regs28[0x1844]==0x700000);running=0;}
static void VdInitializeRingBuffer(U b,U l){assert(b&&l==12);}
static void VdEnableRingBufferRPtrWriteBack(U b,U l){assert((b&4095)==60&&l==6);}
static void VdSetSystemCommandBufferGpuIdentifierAddress(volatile U *p){(void)p;}
static void VdGetSystemCommandBuffer(U *s,U *id){s[0]=s[1]=overlay;*id=++swaps;}
static void VdSwap(volatile U *p,const U *fetch,volatile U *f,U *sys,U id,U *ptr,U *fmt,U *space,U *w,U *h){
 assert(*fmt==6&&!*space&&*w&&*h&&fetch[5]==512);p[63]=id;
 if(!stalled){*f=id;f[13]=(regs28[0x1c5]+64)%8192;}
 if(sys[0])*ptr=0xe1000000;
}
#include "scan28.h"
static U frame[1280*720];
// Independent Xenon Forge tiling reference, byte offset to word index.
static U index28(U x,U y,U pitch){
 U macro=((x>>5)+(y>>5)*(pitch>>5))<<9;
 U micro=((x&7)+((y&6)<<2))<<2;
 U offset=macro+((micro&~15u)<<1)+(micro&15)+((y&8)<<5)+((y&1)<<4);
 return (((offset&~511u)<<3)+((y&16)<<7)+((offset&448)<<2)+((((y&8)>>2)+(x>>3))&3)*64+(offset&63))/4;
}
static void check_size(U w,U h){
 regs28[VIEW28]=w<<16|h;direct28=1;
 assert(start_display()>0&&video28.lutReady);
 draw_display(frame,1280,720);
 assert(regs28[FRONT28]==regs28[MIRROR28]);
 U pitch=regs28[PITCH28];assert(pitch==((w+31)&~31u));
 for(U y=0;y<((h+31)&~31u);y++)for(U x=0;x<pitch;x++){
  U px=x<w&&y<h?frame[(y*720/h)*1280+x*1280/w]:0;
  assert(video28.page[0][index28(x,y,pitch)]==((px<<8)|255));
 }
 {
 static U hd[1920*1080];for(U i=0;i<1920*1080;i++)hd[i]=i*13;
 draw_display(hd,1920,1080);
 for(U y=0;y<h;y++)for(U x=0;x<w;x++)assert(video28.page[1][index28(x,y,pitch)]==((hd[(y*1080/h)*1920+x*1920/w]<<8)|255));
 }
 close_display();assert(!running&&!alive);
}
int main(void){
 for(U k=0;k<1280*720;k++)frame[k]=k*0x1527u;
 allow_lut=1;regs28[FRONT28]=0x700000;
 check_size(640,480);check_size(852,480);check_size(1280,720);check_size(1920,1080);check_size(721,481);
 simulated32=(Mode32){.width=1920,.height=1080,.wide=1};
 check_size(640,480);
 direct28=0;regs28[VIEW28]=640<<16|480;
 regs28[0x1965]=17;
 assert(start_display()==(1920<<16|1080)&&regs28[VIEW28]==(640<<16|480));
 static U screen[1920*1080];draw_display(screen,1920,1080);
 assert(!regs28[0x1964]&&regs28[VIEW28]==(1920<<16|1080));
 draw_display(frame,640,360);
 assert(regs28[0x1964]&&regs28[VIEW28]==(640<<16|360)&&regs28[0x196d]==0x555555);
 assert(regs28[PITCH28]==640&&video28.page[1][index28(58,48,640)]==((frame[48*640+58]<<8)|255));
 static U second[640*360];
 for(int j=0;j<640*360;j++)second[j]=j*73u;
 compositeDisplay33(frame,second,107);
 for(int j=0;j<640*360;j++){
  unsigned px=blend33(frame[j],second[j],107);
  assert(video28.page[0][index28(j%640,j/640,640)]==((px<<8)|255));
 }
 present31(screen,1728,972,1);assert(regs28[0x1964]&&regs28[PITCH28]==1728&&regs28[BOTTOM28]==972);
 present31(screen,1728,974,1);assert(regs28[BOTTOM28]==972);
 draw_display(screen,1920,1080);assert(!regs28[0x1964]&&regs28[PITCH28]==1920);
 close_display();assert(regs28[0x1965]==17&&regs28[VIEW28]==(640<<16|480)&&!alive);
 allocations=0;fail_at=2;assert(start_display()==(640<<16|480));close_display();assert(!alive);
 simulated32.width=1280;simulated32.height=720;
 assert(start_display()==(1280<<16|720));
 screen[0]=0xffffff;screen[1920*1080-1]=0xffffff;
 draw_display(screen,1920,1080);
 assert(video28.page[0][index28(0,0,1280)]==0x5f5f5fff);
 assert(video28.page[0][index28(1279,719,1280)]==0x5f5f5fff);
 close_display();assert(!alive);
 simulated32.interlaced=1;fail_at=0;assert(start_display()==(640<<16|480));close_display();
 simulated32=(Mode32){0};swaps=0;regs28[VIEW28]=0;assert(start_display()<0&&!running);
 regs28[VIEW28]=640<<16|480;
 for(int j=1;j<=4;j++){
  allocations=0;fail_at=j;int result=start_display();
  if(j<3)assert(result<0);else{assert(result>0&&!video28.active);close_display();}
  assert(!running&&!alive);
 }
 fail_at=allow_lut=0;assert(start_display()>0&&!video28.lutReady);
 draw_display(frame,1280,720);assert(!swaps);
 overlay=1;draw_display(frame,1280,720);assert(video28.guide&&regs28[FRONT28]==0x800000);
 overlay=0;for(int n=0;n<260;n++)draw_display(frame,1280,720);
 assert(video28.active&&!video28.guide);
 stalled=1;for(int n=0;n<135;n++)draw_display(frame,1280,720);
 assert(!video28.active&&running&&regs28[FRONT28]==video28.physical[video28.back^1]);
 close_display();close_display();assert(!alive&&!running);
 puts("OK: 5 surfaces, LUT, invalid mode, 4 allocation failures, overlay, ring wrap, stalled ring, restore");
}
