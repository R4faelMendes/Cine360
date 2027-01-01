#define CINE_APP31
#include "xnet31.h"
#include "io31.h"
#include "player.h"
#include "cache25.h"
static void log6(const char*);
#include "connect29.h"
#include "prefetch31.h"
static void first26(void);
static void capture28(void);
static void repeat31(void);
#include "remote.h"
#include "hls.h"
#include "ui.h"
#define LOG28 "Cine360-040.txt"
#include "log28.h"
#include "scan28.h"
#include "load40.h"
#include "capture28.h"
extern U XamInputSetState(U,U,const void*);
static void buzz26(void){
 W motor[2]={12000,18000};
 if(!XamInputSetState(0,0,motor)){
 pause_ms(150);motor[0]=motor[1]=0;XamInputSetState(0,0,motor);
 }
}
static void first26(void){}
static int graphical6(void){
 log6("20 Iniciando video\r\n");
 U size=start_display();
 if((int)size<=0){log6("21 Video recusado\r\n");return -(int)size;}
 screen30=(size==(1920u<<16|1080u));
 log6("22 Video iniciado\r\n");
 char mode[64];
 char *m=num(add(mode,"22 Tela "),size>>16);add(num(add(m,"x"),size&65535u),"\r\n");log6(mode);
 log6("23 Preparando tela\r\n");ui5();
 if(worker31)trace29("Worker shutdown",shutdown31());
 log6("29 Fechando video\r\n");close_display();return 0;
}
void _start(void *ctx){
 (void)ctx;
 log6("00 Cine360 0.40 build 040 inicio\r\n");
 char session[80];add(num(add(session,"00 Sessao "), (U)(now()/1000)),"\r\n");log6(session);
 buzz26();
 U held=keys();direct28=(held&0x100)!=0;
 log6("01 Cine360 0.40 diagnostico\r\n");
 int r=graphical6();
 if(r){char line[64];add(num(add(line,"26 Erro de video "),r),"\r\n");log6(line);}
 log6("90 Saida do aplicativo\r\n");
 XamLoaderLaunchTitle(NULL,0);
}
typedef U Word31 __attribute__((may_alias));
void *memcpy(void *dst,const void *src,size_t n){
 unsigned char *d=dst;const unsigned char *s=src;
 if(!(((uintptr_t)d|(uintptr_t)s)&3)){
  while(n>=16){
   Word31 *a=(Word31*)d;const Word31 *b=(const Word31*)s;
   a[0]=b[0];a[1]=b[1];a[2]=b[2];a[3]=b[3];n-=16;d+=16;s+=16;
  }
 }
 while(n--)*d++=*s++;
 return dst;
}
void *memmove(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;if(d<=s)return memcpy(dst,src,n);while(n){n--;d[n]=s[n];}return dst;}
void *memset(void *dst,int v,size_t n){unsigned char *d=dst;while(n--)*d++=v;return dst;}
int memcmp(const void *x,const void *y,size_t n){const unsigned char *a=x,*b=y;while(n--){int r=*a++-*b++;if(r)return r;}return 0;}
int bcmp(const void *x,const void *y,size_t n){return memcmp(x,y,n);}
size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}


void rust_eh_personality(void){}


#include <math.h>
int __fpclassify(double d){return __builtin_fpclassify(FP_NAN,FP_INFINITE,FP_NORMAL,FP_SUBNORMAL,FP_ZERO,d);}
void *sbrk(int n){(void)n;return (void*)-1;}
