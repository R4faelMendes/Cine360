// Isolate LUT, scanout and return to dashboard. No app UI, network, audio or JS.
#include <stdint.h>
#include <stddef.h>
#include <string.h>
typedef unsigned U;
typedef unsigned short W;
#include "files.h"
#define LOG28 "Cores-028.txt"
static void pause_ms(int);
#include "log28.h"
extern void KeDelayExecutionThread(int,int,long long *);
extern U XamInputGetState(U,U,void *);
extern void XamLoaderLaunchTitle(const char *,U);
static void pause_ms(int ms){long long t=-10000LL*ms;KeDelayExecutionThread(0,0,&t);}
#include "scan28.h"
static unsigned pattern[720][1280];
void _start(void *ctx){
 (void)ctx;
 direct28=1;
 log6("00 Cores 0.28 inicio\r\n");
 if(start_display()>0){
  const unsigned colors[4]={0xff,0xff00,0xff0000,0xffffff};
  for(U y=0;y<720;y++)for(U x=0;x<1280;x++)pattern[y][x]=colors[x/320];
  draw_display(&pattern[0][0],1280,720);
  log6("28 Vermelho verde azul branco\r\n");
  for(int i=0;i<200;i++){
   struct {U id;W buttons;unsigned char more[26];} k={0};
   if(!XamInputGetState(0,0,&k)&&(k.buttons&0x2000))break;
   pause_ms(50);
  }
  close_display();
 }else log6("80 Falha ao iniciar video\r\n");
 log6("90 Solicitando painel\r\n");
 XamLoaderLaunchTitle(NULL,0);
}
void *memcpy(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;while(n--)*d++=*s++;return dst;}
void *memmove(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;if(d<=s)return memcpy(dst,src,n);while(n){n--;d[n]=s[n];}return dst;}
void *memset(void *dst,int v,size_t n){unsigned char *d=dst;while(n--)*d++=v;return dst;}
int memcmp(const void *x,const void *y,size_t n){const unsigned char *a=x,*b=y;while(n--){int r=*a++-*b++;if(r)return r;}return 0;}
int bcmp(const void *x,const void *y,size_t n){return memcmp(x,y,n);}
size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}
