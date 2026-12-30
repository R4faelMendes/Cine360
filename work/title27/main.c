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
#include "cache25.h"
static int check(void){
 static U wsa[256];static int started;
 if(!started){if(NetDll_XNetStartup(1,0)||NetDll_WSAStartup(1,0x202,wsa))return 6;started=1;}
 http12=0;U ip=cached25(host6,now()),second=0;int cached=ip!=0;
retry25:
 if(!ip){
 DNS *dns=0;
 if(NetDll_XNetDnsLookup(1,host6,0,&dns)||!dns)return 7;
 for(int i=0;i<250&&dns->status!=0;i++)pause_ms(20);
 ip=(!dns->status&&dns->count)?dns->ip[0]:0;
 if(ip&&dns->count>1&&dns->ip[1]!=ip)second=dns->ip[1];
 NetDll_XNetDnsRelease(1,dns);if(!ip)return 7;remember25(host6,ip,now());}
connect26: ;
 int fd=NetDll_socket(1,2,1,6);if(fd==-1)return 8;
 U addr[4]={0x000201bb,ip,0,0};int timeout=8000;
 NetDll_setsockopt(1,fd,65535,0x1005,&timeout,4);NetDll_setsockopt(1,fd,65535,0x1006,&timeout,4);
 int result=8;
 if(!NetDll_connect(1,fd,addr,16)){
 unsigned long long t;unsigned char seed[48];XeCryptRandom(seed,48);KeQuerySystemTime(&t);
 unsigned long long sec=t/10000000ULL;
 result=download(fd,584754+(U)(sec/86400),(U)(sec%86400),seed);

 }
 NetDll_closesocket(1,fd);
 if((result==8||result>=100)&&second&&!http12&&!post){ip=second;second=0;remember25(host6,ip,now());goto connect26;}
 if(result==8||result>=100){remember25(host6,0,0);if(cached&&!post){cached=0;ip=0;goto retry25;}}
 return result;
}
static void log6(const char*);
static void first26(void);
#include "remote.h"
#include "hls.h"
#include "ui.h"
static void log6(const char*);
static W *to16(W *d,const char *s){
 while(*s){U c=(unsigned char)*s++;
 if(c>=192&&c<224&&*s)c=((c&31)<<6)|(*s++&63);
 else if(c>=224&&c<240&&s[0]&&s[1]){c=((c&15)<<12)|((s[0]&63)<<6)|(s[1]&63);s+=2;}
 else if(c>=128)c='?';
 *d++=c;}*d=0;return d;
}
static W body[1024];
static int menu(const W *title,const W *a,const W *b,const W *c){
 const W *buttons[]={a,b,c};U result[4]={0},len=0;volatile U ov[16]={0};
 extern int NtCreateEvent(U*,void*,U,U);extern int NtClose(U);
 U event=0;if(NtCreateEvent(&event,0,0,0)<0)return -1;ov[3]=event;
 U code=XamShowMessageBoxUI(0,title,body,c?3:b?2:1,buttons,0,0,result,ov);
 if(code==997)code=XamGetOverlappedResult(ov,&len,1);
 NtClose(event);pause_ms(180);return code?-1:(int)result[0];
}
static void browse(int tab){
 int page=0,total=tab==2?count:tab?22:24;
 for(;;){
 W *p=body;for(int i=page;i<page+5&&i<total;i++){p=to16(p,tab==2?live[i]:titles[tab][i]);p=to16(p,"\n");}
 int a=menu(tab==2?u"Catálogo online":tab?u"Séries salvas":u"Filmes salvos",u"Próxima",u"Anterior",u"Voltar");
 if(a<0||a>=2)return;
 page=a?(page?page-5:(total-1)/5*5):(page+5>=total?0:page+5);
 }}
static int ready26;
static void log6(const char *line){
 if(!ready26)return;
 static U end;
 const char *file="game:\\Cine360-027.txt";
 U h=CreateFileA(file,0x40000000,1,0,4,128,0);
 if(!h||h==0xffffffff)return;
 extern int NtWriteFile(U,U,U,U,U*,const void*,U,int64_t*);
 int64_t off=end;U io[2]={0};
 unsigned long long current[4]={0};
 if(NtQueryInformationFile(h,io,current,24,5)||current[1]>1048576){NtClose(h);return;}
 off=current[1];
 if(!NtWriteFile(h,0,0,0,io,line,strlen(line),&off))end+=io[1];
 NtClose(h);
}
// Never release a framebuffer while the GPU might still be reading it.
void gpu_wait27(U stage,U tick){
 static unsigned long long start;
 unsigned long long t=now();
 if(tick==1||t<start)start=t;
 if(t-start<3000000ULL&&tick<2048)return;
 char line[72];add(num(add(line,"GPU timeout etapa "),stage),"\r\n");log6(line);
 XamLoaderTerminateTitle();
 for(;;)pause_ms(100);
}
static void simple6(void){
 for(;;){
 to16(body,"Modo simples. Os títulos salvos funcionam sem rede. B volta. Use Online para consultar o catálogo.");
 int b=menu(u"Biblioteca",u"Filmes",u"Séries",u"Online");
 if(b<0||b>2)return;
 if(b==2){
 int r=request5("/desktop/1.2.2/?page=home",0);if(!r)r=parse_titles();
 if(r){to16(body,"Falha na conexão. Confira a rede e a data do Xbox.");menu(u"MegaFlix",u"Voltar",0,0);return;}
 }
 browse(b);return;
 }}
extern U XamInputSetState(U,U,const void*);
static void buzz26(void){
 W motor[2]={12000,18000};
 if(!XamInputSetState(0,0,motor)){
 pause_ms(150);motor[0]=motor[1]=0;XamInputSetState(0,0,motor);
 }
}
static void first26(void){ready26=1;buzz26();}
static int graphical6(void){
 log6("20 Iniciando video\r\n");
 U size=start_display();
 if((int)size<=0){log6("21 Video recusado\r\n");return -(int)size;}
 log6("22 Video iniciado\r\n");
 sw=size>>16;sh=size&65535;
 if(!sw||!sh||sw>1920||sh>1080){close_display();return 6;}
 canvas=NULL;
 if(sw!=1280||sh!=720){
 canvas=malloc((size_t)sw*sh*sizeof(U));
 if(!canvas){close_display();return 27;}
 }
 log6("23 Preparando tela\r\n");ui5();
 log6("29 Fechando video\r\n");close_display();free(canvas);canvas=NULL;return 0;
}
static int welcome25(void){
 static const W *buttons[]={u"Abrir Cine360",u"Biblioteca simples",u"Sair"};
 static U result[4];static volatile U ov[16];
 extern int NtCreateEvent(U*,void*,U,U);
 U event=0,len=0;
 if(NtCreateEvent(&event,0,0,0)<0)return 0;
 ov[3]=event;
 log6("02 Menu do sistema solicitado\r\n");
 U code=XamShowMessageBoxUI(0,u"Cine360 0.27",u"Escolha o modo de abertura. A biblioteca simples funciona sem iniciar o player.",3,buttons,0,0,result,ov);
 if(code==997){
 log6("03 Aguardando escolha\r\n");
 extern int NtWaitForSingleObjectEx(U,signed char,unsigned char,long long*);
 long long timeout=-80000000LL;
 int status=NtWaitForSingleObjectEx(event,1,0,&timeout);
 if(status){log6("04 Menu sem resposta, iniciando video\r\n");return 0;}
 code=XamGetOverlappedResult(ov,&len,0); }
 NtClose(event);
 if(code){log6("05 Menu indisponivel\r\n");return 0;}
 log6("06 Escolha recebida\r\n");pause_ms(200);
 return result[0]<3?(int)result[0]:2;
}

void _start(void *ctx){
 (void)ctx;
 ready26=1;
 log6("00 Entrada 0.27\r\n");
 buzz26();
 U held=keys();
 log6("01 Cine360 0.27 diagnostico\r\n");
 int choice=(held&0x4000)?1:(held&0x8000)?welcome25():0;
 if(choice==2){XamLoaderTerminateTitle();return;}
 if(choice==1){log6("10 Biblioteca simples\r\n");simple6();XamLoaderTerminateTitle();return;}
 int r=graphical6();
 if(r){ready26=1;char line[64];add(num(add(line,"26 Erro de video "),r),"\r\n");log6(line);simple6();}
 log6("90 Saida do aplicativo\r\n");
 XamLoaderTerminateTitle();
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
