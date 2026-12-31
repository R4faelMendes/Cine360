// The network code uses file-local buffers. Build a second copy here so
// art, metadata and HLS lookahead never share TLS state with playback.
#define CINE_WORKER31
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "xnet31.h"
#pragma clang diagnostic pop
#include "io31.h"
#ifndef CINE_STREAM_CHECK
#include "uphost36.h"
#endif
#include "cache25.h"
static void log6(const char *s){(void)s;} // Only the title thread writes the log.
static uint64_t now(void){unsigned long long t;KeQuerySystemTime(&t);return t/10;}
#include "connect29.h"
#include "jpeg31.h"
#include "artcache35.h"

extern int ExCreateThread(U*,U,U*,void*,void*,void*,U);
extern void ExTerminateThread(U);
extern int NtWaitForSingleObjectEx(U,U,U,const int64_t*);
extern int NtClose(U);
static U thread31;
Job31 job31;
unsigned char *takeVideo31(unsigned char *empty){
 unsigned char *filled=block6;block6=empty;return filled;
}
static int scalePoster31(void){
 int w,h,n;
 if(len6>600000||!stbi_info_from_memory(block6,len6,&w,&h,&n)||w<=0||h<=0||w>768||h>768)return 14;
 unsigned char *rgb=stbi_load_from_memory(block6,len6,&w,&h,&n,3);
 if(!rgb)return 14;
 int width=job31.kind==LARGE35?ART_W35:CARD_W31,height=job31.kind==LARGE35?ART_H35:CARD_H31;
 int cw=w,ct=h;
 if(w*height>h*width)cw=h*width/height;else ct=w*height/width;
 int map[ART_W35];for(int x=0;x<width;x++)map[x]=((w-cw)/2+x*cw/width)*3;
 for(int y=0;y<height;y++){
  const unsigned char *row=rgb+3*w*((h-ct)/2+y*ct/height);
  for(int x=0;x<width;x++){
   const unsigned char *s=row+map[x];
   job31.pixels[y*width+x]=s[0]|s[1]<<8|s[2]<<16;
  }
 }
 free(rgb);return 0;
}
static U run31(void *arg){
 (void)arg;
 while(!__atomic_load_n(&job31.stop,__ATOMIC_ACQUIRE)){
  if(state31()!=BUSY31){
   if(coverSocket31!=-1&&now()-lastCover31>(stream35?14000000:3500000))closeCover31();
   pause_ms(stream35?3:12);continue;
  }
  uint64_t start=now();len6=0;http12=0;
  int r=target6(job31.url,2);
#ifndef CINE_STREAM_CHECK
  if(job31.kind==VIDEO31&&source17(job31.url)!=6)r=13;
#endif
  job31.disk=0;job31.reused=0;
  int poster=job31.kind==COVER31||job31.kind==LARGE35;
  const char *key=poster?strstr(job31.url,"/w"):NULL;
  if(!r&&poster&&key&&cachedArt35(key)){
   if(!scalePoster31()){job31.disk=1;goto ready35;}
   len6=0;
  }
  if(!r&&job31.kind==SEASON32&&!strcmp(host6,SERVER))post=1;
  job31.reused=0;closeOnly31=0;stream35=job31.kind==VIDEO31;
  if(coverSocket31!=-1){
   if(!r&&(poster||stream35)&&persistent31()&&!strcmp(socketHost35,host6)&&start-lastCover31<(stream35?14000000:3500000)){
    r=sendCover31();
    if(!r)job31.reused=1;
    if(r||!framed31)closeCover31();
    if(r)r=0; // Retry once on a fresh connection below.
   }else closeCover31();
  }
  if(!r&&!job31.reused){
   r=check();
   if(r&&(poster||stream35)&&http12==200){
    closeOnly31=1;r=check();
   }
  }
  if(coverSocket31!=-1)lastCover31=now();
  if(!r&&poster){
   r=scalePoster31();if(!r&&key)saveArt35(key);
  }
 ready35:
  job31.status=r;job31.http=http12;job31.bytes=block6;job31.length=len6;
  job31.ms=(U)((now()-start)/1000);
  publish31(DONE31);
 }
 if(artFile35&&artFile35!=~0u)NtClose(artFile35);
 closeCover31();return 0;
}
static void startup31(U (*entry)(void*),void *context){ExTerminateThread(entry(context));}
int launch31(void){
 U id=0;
 int rc=ExCreateThread(&thread31,1024*1024,&id,(void*)startup31,(void*)run31,NULL,0x10000000);
 if(rc<0)rc=ExCreateThread(&thread31,1024*1024,&id,(void*)startup31,(void*)run31,NULL,0);
 if(rc<0||!thread31)return rc?rc:-1;
 return 0;
}
int shutdown31(void){
 __atomic_store_n(&job31.stop,1,__ATOMIC_RELEASE);
 int64_t limit=-15000000;
 int status=NtWaitForSingleObjectEx(thread31,0,0,&limit);
 NtClose(thread31);
 return status; // Storage stays valid through XamLoaderLaunchTitle even on timeout.
}
