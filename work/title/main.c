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
#include "sound.h"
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
 if(!result)result=parse_titles();
 }
 NetDll_closesocket(1,fd);return result;
}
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
void _start(void *ctx){
 pause_ms(800);
 for(;;){
 to16(body,"Catálogo em português • teste de conexão\nEsta versão XEX não reproduz vídeos.\nUse o controle 1.");
 int a=menu(u"Cine360  0.4",u"Online",u"Biblioteca",u"Sair");
 if(a==1){to16(body,"Catálogo offline e teste de som. Abaixe o volume antes de testar.");int b=menu(u"Biblioteca",u"Filmes",u"Séries",u"Teste AAC");if(b==0||b==1)browse(b);else if(b==2){int r=tone_test();to16(body,r==1?"Falha na decodificação AAC.":r==2?"AAC decodificado. Falha ao abrir a saída.":r==3?"AAC decodificado. Saída sem resposta.":"Tom AAC enviado à saída de áudio.");menu(u"Áudio",u"Voltar",0,0);}}
 else if(a==0){
 int e=check();if(!e){browse(2);continue;}
 W *p=to16(body,e>=100?"Falha TLS. Confira a data do console.":e==7?"Falha de DNS.":e==8?"Sem conexão TCP.":e==6?"Rede indisponível.":e==5?"Títulos não encontrados.":"Resposta HTTPS indisponível.");
 p=to16(p,"\nCódigo ");*p++='0'+e/100;*p++='0'+e/10%10;*p++='0'+e%10;*p=0;
 menu(u"Conexão MegaFlix",u"Voltar",0,0);
 }else break;
 }
 XamLoaderTerminateTitle();
}
void *memcpy(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;while(n--)*d++=*s++;return dst;}
void *memmove(void *dst,const void *src,size_t n){unsigned char *d=dst;const unsigned char *s=src;if(d<=s)return memcpy(dst,src,n);while(n){n--;d[n]=s[n];}return dst;}
void *memset(void *dst,int v,size_t n){unsigned char *d=dst;while(n--)*d++=v;return dst;}
int memcmp(const void *x,const void *y,size_t n){const unsigned char *a=x,*b=y;while(n--){int r=*a++-*b++;if(r)return r;}return 0;}
int bcmp(const void *x,const void *y,size_t n){return memcmp(x,y,n);}
size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}


