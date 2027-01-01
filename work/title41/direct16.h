#include <string.h>
#include "catalog16.h"
static char data16[131072];
static int refresh16(void){
 U f=CreateFileA("game:\\Videos\\catalogo.m3u",0x80000000,1,NULL,3,128,0);
 if(!f||f==0xffffffff){
 char sample[]="#EXTM3U\n#EXTINF:-1,Big Buck Bunny (480p)\n" SAMPLE16 "\n";
 return parse16(sample)?0:14;
 }
 U io[2]={0};unsigned long long info[4]={0};int64_t off=0;
 int ok=!NtQueryInformationFile(f,io,info,24,5)&&info[1]&&info[1]<sizeof data16&&
 !NtReadFile(f,0,0,0,io,data16,(U)info[1],&off)&&io[1]==info[1];
 NtClose(f);if(!ok)return 15;
 data16[io[1]]=0;if(strlen(data16)!=io[1])return 14;
 char *p=data16;
 if(!strncmp(p,"https://",8)){
 char *url=line6(&p);if(*p||strlen(url)>=500)return 13;
 int r=load6(url,2);event12("M3U",r);if(r)return r;
 if(!len6||len6>=sizeof data16||strlen((char*)block6)!=len6)return 14;
 memcpy(data16,block6,len6+1);p=data16;
 }
 return parse16(p)?0:14;
}
static void direct16(void){
 status5("Lendo Videos/catalogo.m3u...");
 int r=refresh16();if(r){num(add(note,"Falha na lista. Código "),r);return;}
 note[0]=0;int at=0;U prev=keys();
 for(;;){
 rect5(0,0,640,360,BG5);text5(24,20,2,GREEN5,"CINE360  /  DIRETOS",22);
 for(int i=at/8*8;i<total16&&i<at/8*8+8;i++){
 int y=60+i%8*29;
 if(i==at)rect5(20,y-5,600,26,0x42382d);
 text5(30,y,1,i==at?GREEN5:WHITE5,streams16[i].name,70);
 }
 text5(24,302,1,SOFT5,note,70);
 text5(24,330,1,WHITE5,"Cima/baixo  Escolher   A  Reproduzir   B  Voltar",65);flip();
 U a=0;while(!a){pause_ms(16);U k=keys();a=k&~prev;prev=k;}
 note[0]=0;
 if(a&0x2000)return;
 if(a&3)at=(at+total16+(a&1?-1:1))%total16;
 if(a&0x1000){
 text5(24,302,1,GREEN5,"Abrindo por HTTPS...",32);flip();
 r=play_url6(streams16[at].url);
 if(r)num(add(note,"Erro de reprodução. Código "),r);else add(note,"Reprodução encerrada.");
 prev=keys();
 }
 }
}
static int linked16(void){
 filename5();char key[48];size_t n=strlen(name5);
 if(n<=17||n-17>=sizeof key)return -1;
 memcpy(key,name5+13,n-17);key[n-17]=0;
 return match16(key);
}


