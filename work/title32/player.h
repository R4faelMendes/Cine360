#include <stdio.h>
#include <stdlib.h>

extern int start_display(void);
extern void draw_display(U*,U,U),close_display(void);
extern U XamInputGetState(U,U,void*);
extern void *ExAllocatePool(U);
extern void ExFreePool(void*);
void *malloc(size_t n){if(n>32*1024*1024)return NULL;U *b=ExAllocatePool(n+16);if(!b)return NULL;b[0]=n;return b+4;}
void free(void *p){if(p)ExFreePool((U*)p-4);}
void *calloc(size_t n,size_t k){if(k&&n>0x7fffffff/k)return NULL;void *p=malloc(n*k);if(p)memset(p,0,n*k);return p;}
void *realloc(void *p,size_t n){void *q=malloc(n);if(!q)return NULL;if(p){U size=((U*)p)[-4];memcpy(q,p,size<n?size:n);free(p);}return q;}
extern int XAudioRegisterRenderDriverClient(void*,void**),XAudioUnregisterRenderDriverClient(void*),XAudioSubmitRenderDriverFrame(void*,const float*);
static volatile U played,queued,paused;
static short stereo[32768][2];
static float planes[1536] __attribute__((aligned(128)));
static void *volatile handle;
static void tick(void *ctx){(void)ctx;
 void *h=handle;if(!h)return;
 U at=played,top=queued;
 for(U j=0;j<256;j++){
 int sound=!paused&&at!=top;
 planes[j]=sound?stereo[at&32767][0]/32768.0f:0;
 planes[256+j]=sound?stereo[at&32767][1]/32768.0f:0;
 if(sound)at++;
 }
 if(XAudioSubmitRenderDriverFrame(h,planes)>=0)played=at;
}
static struct {void (*callback)(void*);void *ctx;} cb={tick,0};
static void pcm_out(short *pcm,unsigned n,unsigned ch){
 if(!handle)return;
 U q=queued;if(q-played+n>32768)return;
 for(U i=0;i<n;i++){stereo[q&32767][0]=pcm[i*ch];stereo[q&32767][1]=pcm[i*ch+ch-1];q++;}
 __asm__ volatile("sync":::"memory");queued=q;
}
static U keys(void){struct {U id;W buttons;unsigned char state[26];} k={0};
 return XamInputGetState(0,0,&k)?0:k.buttons|(k.state[0]>160?0x10000:0)|(k.state[1]>160?0x20000:0);
}
static unsigned long long now(void){unsigned long long t;KeQuerySystemTime(&t);return t/10;}

static U frame[720][1280];
static U clamp8(int);
#include "seek30.h"
#include "render30.h"
#ifdef CINE_STREAM_CHECK
static U videoFrames29;
#endif
static void flip(void){
#ifdef CINE_STREAM_CHECK
 ++videoFrames29;
#endif
 draw_display(&frame[0][0],1280,720);
}
static U clamp8(int v){return v<0?0:v>255?255:v;}
static unsigned long long nextframe,playStart31;
static int paint31;
static U firstFrame31;
static U previous;
static void showVideo30(int overlay){
 if(playStart31&&!firstFrame31)firstFrame31=(U)((now()-playStart31)/1000)+1;
 if(overlay){paint31=low32?-1:large30;bar30();paint31=0;}
 if(low32){
#ifdef CINE_STREAM_CHECK
 ++videoFrames29;
#endif
 draw_display(&light32[0][0],640,360);return;
 }
 if(!large30){flip();return;}
#ifdef CINE_STREAM_CHECK
 ++videoFrames29;
#endif
 draw_display(&full30[0][0],1920,1080);
}
static int show19(U delay){
 if(delay<10000||delay>200000)delay=40000;

 do{U k=keys(),edge=k&~previous;previous=k;
#ifdef CINE_STREAM_CHECK
 static int probeStep30;
 if(probeStep30==0&&videoFrames29>=25){edge=8;probeStep30++;}
 else if(probeStep30==1&&videoFrames29>=50){edge=4;probeStep30++;}
#endif
 if(k&0x2000)return 1;
 if(edge&0x1010){paused=!paused;nextframe=now();overlay30=now()+3000000;if(paused)showVideo30(1);}
 if(edge&0x30c && total30){jump30=edge&0x104?-1:1;paused=0;overlay30=now()+3500000;return 1;}
 if(edge&3)overlay30=now()+3000000;
 if(!paused&&now()>=nextframe)break;
 pause_ms(paused?15:1);
 }while(1);
 if(now()>nextframe+300000)nextframe=now();
 showVideo30(now()<overlay30);nextframe+=delay;if(total30)current30+=delay/1000;return 0;
}
static int present(unsigned char *pic,U w,U h,U delay){
 return convert18(pic,w,h)||show19(delay);
}
#include "files.h"
extern int NtClose(U),NtQueryInformationFile(U,U*,void*,U,U),NtReadFile(U,U,U,U,U*,void*,U,int64_t*);
#include "avplayer.h"
static int play_media(Media *m){
 played=queued=paused=0;previous=keys();
 void *h=0;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);nextframe=now();
 total30=0;jump30=0;overlay30=now()+3000000;int r=mp4_video(m);total30=0;
 if(handle){if(!r)for(int i=0;i<20&&played!=queued;i++)pause_ms(5);
 handle=0;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 return r==7?0:r;
}
