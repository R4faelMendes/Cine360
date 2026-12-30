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
