#include <stddef.h>
#include <stdint.h>
typedef unsigned U;
typedef unsigned short W;
size_t strlen(const char*s){size_t n=0;while(s[n])++n;return n;}
#include "files.h"
extern int NtClose(U),NtWriteFile(U,U,U,U,U*,const void*,U,int64_t*);
extern void KeDelayExecutionThread(int,int,long long*),XamLoaderTerminateTitle(void);
extern U XamInputGetState(U,U,void*);
static void record(const char *msg){
 U h=CreateFileA("game:\\TESTE24.txt",0x40000000,1,0,4,128,0);
 if(!h||h==0xffffffff)return;
 U io[2]={0};int64_t offset=0;
 int status=NtWriteFile(h,0,0,0,io,msg,strlen(msg),&offset);
 NtClose(h);
 if(status||io[1]!=strlen(msg))return;
}
void _start(void *ctx){
 (void)ctx;
 record("01 Inicio         \r\n");
 int active=0;
 for(int i=0;i<100;i++){
 struct {U id;W buttons;unsigned char state[26];} k;
 if(!XamInputGetState(0,0,&k)){
 active=1;
 if(k.buttons&0x2000){record("03 B pressionado  \r\n");XamLoaderTerminateTitle();return;}
 }
 long long t=-500000;KeDelayExecutionThread(0,0,&t);
 }
 record(active?"04 Controle OK    \r\n":"05 Sem controle   \r\n");
 XamLoaderTerminateTitle();
}

