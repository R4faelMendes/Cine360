#include <stdint.h>
#include <stddef.h>

typedef unsigned U;
typedef unsigned short W;
extern void XamLoaderLaunchTitle(const char *,U);
extern void KeDelayExecutionThread(int,int,long long*);
extern void KeQuerySystemTime(unsigned long long*);
extern void XeCryptRandom(void*,U);
extern int NetDll_XNetStartup(U,void*),NetDll_WSAStartup(U,U,void*);
typedef struct {volatile int status;U count,ip[8];} DNS;
extern int NetDll_XNetDnsLookup(U,const char*,U,DNS**),NetDll_XNetDnsRelease(U,DNS*);
extern int NetDll_socket(U,U,U,U),NetDll_connect(U,int,void*,U),NetDll_closesocket(U,int);
extern int NetDll_send(U,int,const void*,U,U),NetDll_recv(U,int,void*,U,U);
extern int NetDll_setsockopt(U,int,U,U,const void*,U);
static int reader(void *p,unsigned char *b,size_t n){int r=NetDll_recv(1,*(int*)p,b,n,0);return r>0?r:-1;}
static int writer(void *p,const unsigned char *b,size_t n){int r=NetDll_send(1,*(int*)p,b,n,0);return r>0?r:-1;}
#include "tls.h"
static void pause_ms(int ms){long long t=-10000LL*ms;KeDelayExecutionThread(0,0,&t);}
#include "player.h"
#include "cache25.h"
static void log6(const char*);
#include "connect29.h"
static void first26(void);
static void capture28(void);
#include "remote.h"
#include "hls.h"
#include "ui.h"
#define LOG28 "Cine360-030.txt"
#include "log28.h"
#include "scan28.h"
#include "capture28.h"
extern U XamInputSetState(U,U,const void*);
static void buzz26(void){
 W motor[2]={12000,18000};
 if(!XamInputSetState(0,0,motor)){
 pause_ms(150);motor[0]=motor[1]=0;XamInputSetState(0,0,motor);
 }
}
static void first26(void){buzz26();}
static int graphical6(void){
 log6("20 Iniciando video\r\n");
 U size=start_display();
 if((int)size<=0){log6("21 Video recusado\r\n");return -(int)size;}
 screen30=(size==(1920u<<16|1080u));
 log6("22 Video iniciado\r\n");
 char mode[64];
 char *m=num(add(mode,"22 Tela "),size>>16);add(num(add(m,"x"),size&65535u),"\r\n");log6(mode);
 log6("23 Preparando tela\r\n");ui5();
 log6("29 Fechando video\r\n");close_display();return 0;
}
void _start(void *ctx){
 (void)ctx;
 log6("00 Cine360 0.30 build 030 inicio\r\n");
 char session[80];add(num(add(session,"00 Sessao "), (U)(now()/1000)),"\r\n");log6(session);
 buzz26();
 U held=keys();direct28=(held&0x100)!=0;
 log6("01 Cine360 0.30 diagnostico\r\n");
 int r=graphical6();
 if(r){char line[64];add(num(add(line,"26 Erro de video "),r),"\r\n");log6(line);}
 log6("90 Saida do aplicativo\r\n");
 XamLoaderLaunchTitle(NULL,0);
}
void *memcpy(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;while(n--)*d++=*s++;return dst;}
void *memmove(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;if(d<=s)return memcpy(dst,src,n);while(n){n--;d[n]=s[n];}return dst;}
void *memset(void *dst,int v,size_t n){unsigned char *d=dst;while(n--)*d++=v;return dst;}
int memcmp(const void *x,const void *y,size_t n){const unsigned char *a=x,*b=y;while(n--){int r=*a++-*b++;if(r)return r;}return 0;}
int bcmp(const void *x,const void *y,size_t n){return memcmp(x,y,n);}
size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}


void rust_eh_personality(void){}


#include <math.h>
int __fpclassify(double d){return __builtin_fpclassify(FP_NAN,FP_INFINITE,FP_NORMAL,FP_SUBNORMAL,FP_ZERO,d);}
void *sbrk(int n){(void)n;return (void*)-1;}
