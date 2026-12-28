#include <stdint.h>
#include <stddef.h>
#include "items.h"
typedef unsigned U;
typedef unsigned short W;
extern U XamShowMessageBoxUI(U,const W*,const W*,U,const W**,U,U,U*,volatile U*);
extern U XamGetOverlappedResult(volatile U*,U*,U);
extern void XamLoaderTerminateTitle(void);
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
static int check(void){
 static U wsa[256];static int started;
 if(!started){if(NetDll_XNetStartup(1,0)||NetDll_WSAStartup(1,0x202,wsa))return 6;started=1;}
 DNS *dns=0;
 if(NetDll_XNetDnsLookup(1,SERVER,0,&dns)||!dns)return 7;
 for(int i=0;i<250&&dns->status!=0;i++)pause_ms(20);
 U ip=(!dns->status&&dns->count)?dns->ip[0]:0;
 NetDll_XNetDnsRelease(1,dns);if(!ip)return 7;
 int fd=NetDll_socket(1,2,1,6);if(fd==-1)return 8;
 U addr[4]={0x000201bb,ip,0,0};int timeout=8000;
 NetDll_setsockopt(1,fd,65535,0x1005,&timeout,4);NetDll_setsockopt(1,fd,65535,0x1006,&timeout,4);
 int result=8;
 if(!NetDll_connect(1,fd,addr,16)){
 unsigned long long t;unsigned char seed[48];XeCryptRandom(seed,48);KeQuerySystemTime(&t);
 unsigned long long sec=t/10000000ULL;
 result=download(fd,584754+(U)(sec/86400),(U)(sec%86400),seed);
 
 }
 NetDll_closesocket(1,fd);return result;
}
 #include "remote.h"
#include "ui.h"
void _start(void *ctx){
 pause_ms(600);U size=start_display();sw=size>>16;sh=size&65535;
 if(sw&&sh&&sw<=1920&&sh<=1080){
 canvas=malloc(sw*sh*4);if(canvas){ui5();free(canvas);}
 }
 if(size)close_display();XamLoaderTerminateTitle();
}
void *memcpy(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;while(n--)*d++=*s++;return dst;}
void *memmove(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;if(d<=s)return memcpy(dst,src,n);while(n){n--;d[n]=s[n];}return dst;}
void *memset(void *dst,int v,size_t n){unsigned char *d=dst;while(n--)*d++=v;return dst;}
int memcmp(const void *x,const void *y,size_t n){const unsigned char *a=x,*b=y;while(n--){int r=*a++-*b++;if(r)return r;}return 0;}
int bcmp(const void *x,const void *y,size_t n){return memcmp(x,y,n);}
size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}


void rust_eh_personality(void){}

