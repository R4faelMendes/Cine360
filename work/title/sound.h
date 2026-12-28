#include "neaacdec.h"
#include "tone.h"
extern void *ExAllocatePool(U);
extern void ExFreePool(void*);
void *malloc(size_t n){return ExAllocatePool(n);}
void free(void *p){if(p)ExFreePool(p);}
extern int XAudioRegisterRenderDriverClient(void*,void**);
extern int XAudioUnregisterRenderDriverClient(void*);
extern int XAudioSubmitRenderDriverFrame(void*,const float*);
static short mono[80000];
static volatile U pos,limit;
static void *volatile handle;
static float planes[6*256] __attribute__((aligned(128)));
static void audio_tick(void *arg){
 void *h=handle;if(!h||pos>=limit)return;
 U i=pos;
 for(U j=0;j<256;j++){
 float f=i<limit?mono[i++]/65536.0f:0;
 planes[j]=planes[256+j]=f;
 }
 if(XAudioSubmitRenderDriverFrame(h,planes)>=0)pos=i;
}
static struct {void (*callback)(void*);void *ctx;} cb={audio_tick,0};
static int tone_test(void){
 NeAACDecHandle d=NeAACDecOpen();if(!d)return 1;
 unsigned long hz=0;unsigned char ch=0;
 U left=sizeof tone-64;unsigned char *src=tone;
 long skip=NeAACDecInit(d,src,left,&hz,&ch);
 if(skip<0||skip>=left||hz!=48000||ch!=2){NeAACDecClose(d);return 1;}
 src+=skip;left-=skip;limit=pos=0;
 while(left>7){
 NeAACDecFrameInfo f={0};short *p=NeAACDecDecode(d,&f,src,left);
 if(f.error||!f.bytesconsumed||f.bytesconsumed>left||f.channels!=2||!p)break;
 for(U j=0;j<f.samples&&limit<80000;j+=2)mono[limit++]=p[j];
 src+=f.bytesconsumed;left-=f.bytesconsumed;
 }
 NeAACDecClose(d);if(limit<40000)return 1;
 void *h=0;
 if(XAudioRegisterRenderDriverClient(&cb,&h)<0||!h)return 2;
 handle=h;
 for(U j=0;j<400&&pos<limit;j++)pause_ms(10);
 pause_ms(100);handle=0;XAudioUnregisterRenderDriverClient(h);
 return pos<limit?3:0;
}
