#include <stdint.h>
#include <stddef.h>
typedef unsigned U;
typedef unsigned short W;
extern int XamShowMessageBoxUI(U,const W*,const W*,U,const W**,U,U,U*,volatile U*);
extern U XamGetOverlappedResult(volatile U*,U*,U);
extern int NtCreateEvent(U*,void*,U,U),NtClose(U);
extern void KeDelayExecutionThread(int,int,long long*);
extern void XamLoaderTerminateTitle(void);
static volatile U ov[16];static U answer[4];
static const W *buttons[]={u"Fechar"};
static void wait_boot(int ms){long long time=-10000LL*ms;KeDelayExecutionThread(0,0,&time);}
void _start(void *ctx){
 wait_boot(1800);
 U h=0,n=0;
 if(NtCreateEvent(&h,0,0,0)>=0)ov[3]=h;
 U code=XamShowMessageBoxUI(0,u"Cine360 | Teste básico",u"O XEX abriu e o menu do sistema respondeu. Este teste não usa vídeo próprio, rede ou arquivos.",1,buttons,0,0,answer,ov);
 if(code==997&&h)code=XamGetOverlappedResult(ov,&n,1);
 if(h)NtClose(h);
 if(code)wait_boot(12000);
 XamLoaderTerminateTitle();
}
