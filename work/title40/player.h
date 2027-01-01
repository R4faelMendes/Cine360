#include <stdio.h>
#include <stdlib.h>

extern int start_display(void);
extern void draw_display(U*,U,U),close_display(void);
extern U XamInputGetState(U,U,void*);
extern void *ExAllocatePool(U);
extern void ExFreePool(void*);
// The pool may only be 8-byte aligned on hardware. VMX loads need 16.
// Keep the size at [-4] for realloc and the pool offset at [-3].
void *malloc(size_t n){
 if(n>32*1024*1024)return NULL;
 void *base=ExAllocatePool(n+31);
 if(!base)return NULL;
 U *p=(U*)(((uintptr_t)base+31)&~(uintptr_t)15);
 p[-4]=(U)n;p[-3]=(U)((uintptr_t)p-(uintptr_t)base);
 return p;
}
void free(void *p){if(p)ExFreePool((unsigned char*)p-((U*)p)[-3]);}
void *calloc(size_t n,size_t k){if(k&&n>0x7fffffff/k)return NULL;void *p=malloc(n*k);if(p)memset(p,0,n*k);return p;}
void *realloc(void *p,size_t n){void *q=malloc(n);if(!q)return NULL;if(p){U size=((U*)p)[-4];memcpy(q,p,size<n?size:n);free(p);}return q;}
extern int XAudioRegisterRenderDriverClient(void*,void**),XAudioUnregisterRenderDriverClient(void*),XAudioSubmitRenderDriverFrame(void*,const float*);
static volatile U played,queued,paused,buffering33;
static short stereo[131072][2];
static float planes[1536] __attribute__((aligned(128)));
static void *volatile handle;
static void tick(void *ctx){(void)ctx;
 void *h=handle;if(!h)return;
 U at=played,top=__atomic_load_n(&queued,__ATOMIC_ACQUIRE);
 for(U j=0;j<256;j++){
 int sound=!paused&&!buffering33&&at!=top;
 planes[j]=sound?stereo[at&131071][0]/32768.0f:0;
 planes[256+j]=sound?stereo[at&131071][1]/32768.0f:0;
 if(sound)at++;
 }
 if(XAudioSubmitRenderDriverFrame(h,planes)>=0)__atomic_store_n(&played,at,__ATOMIC_RELEASE);
}
static struct {void (*callback)(void*);void *ctx;} cb={tick,0};
static void pcm_out(short *pcm,unsigned n,unsigned ch){
 if(!handle)return;
 U q=queued;if(q-__atomic_load_n(&played,__ATOMIC_ACQUIRE)+n>131072)return;
 for(U i=0;i<n;i++){stereo[q&131071][0]=pcm[i*ch];stereo[q&131071][1]=pcm[i*ch+ch-1];q++;}
 __atomic_store_n(&queued,q,__ATOMIC_RELEASE);
}
#include "stick40.h"
typedef struct {
 U packet; W buttons; unsigned char lt,rt;
 int16_t lx,ly,rx,ry; unsigned char extra[16];
} Pad40;
_Static_assert(offsetof(Pad40,lx)==8&&offsetof(Pad40,ly)==10&&sizeof(Pad40)==32,"XInput layout");
static U input40(int menu){
 static U direction;
 Pad40 k={0};
 if(XamInputGetState(0,0,&k)){if(menu)direction=0;return 0;}
 U result=k.buttons|(k.lt>160?0x10000:0)|(k.rt>160?0x20000:0);
 if(!menu)return result;
 direction=(result&15)?0:direction40(direction,k.lx,k.ly);
 return result|direction;
}
static U keys(void){return input40(0);}
static U menuKeys40(void){return input40(1);}
static unsigned long long now(void){unsigned long long t;KeQuerySystemTime(&t);return t/10;}

static U frame[720][1280];
static U clamp8(int);
#include "seek30.h"
#include "render30.h"
static U clamp8(int v){return v<0?0:v>255?255:v;}
static uint64_t playStart31;
static int paint31;
static U firstFrame31,previous;
#include "movie33.h"
static int present(unsigned char *pic,U w,U h,U delay){
 return convert18(pic,w,h)||enqueue33(delay,0);
}
#include "files.h"
extern int NtClose(U),NtQueryInformationFile(U,U*,void*,U,U),NtReadFile(U,U,U,U,U*,void*,U,int64_t*);
#include "avplayer.h"
static int play_media(Media *m){
 seekAt35=0;seekLatency35=0;played=queued=paused=0;buffering33=1;previous=keys();
 void *h=0;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);
 total30=0;jump30=0;overlay30=now()+3000000;int r=mp4_video(m);stopMovie33(!r);total30=0;
 if(handle){if(!r)for(int i=0;i<20&&played!=queued;i++)pause_ms(5);
 handle=0;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 return r==7?0:r;
}
