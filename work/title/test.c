#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned U;
#define malloc local_alloc
#define free local_free
static void *ExAllocatePool(U n){return NULL;}
static void ExFreePool(void *p){}
static void pause_ms(int ms);
#include "sound.h"
void pause_ms(int ms){audio_tick(0);}
int XAudioRegisterRenderDriverClient(void *v,void **h){*h=v;return 0;}
int XAudioUnregisterRenderDriverClient(void *v){return 0;}
static float peak;
int XAudioSubmitRenderDriverFrame(void *v,const float *p){for(int j=0;j<256;j++)if(p[j]>peak)peak=p[j];return 0;}
int main(){int r=tone_test();printf("result %d, samples %u, peak %.4f\n",r,pos,peak);return r;}
