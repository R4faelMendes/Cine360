#define CreateFileA unused_1
#define NtClose unused_2
#include <winsock2.h>
#undef CreateFileA
#undef NtClose
#include <ws2tcpip.h>
#include <stdio.h>
#include <time.h>
#include <bcrypt.h>
static SOCKET fd;
static int reader(void *p,unsigned char *b,size_t n){int r=recv(fd,(char*)b,n,0);return r>0?r:-1;}
static int writer(void *p,const unsigned char *b,size_t n){int r=send(fd,(char*)b,n,0);return r>0?r:-1;}

#include "tls.h"


static int check(){
 WSADATA w;WSAStartup(MAKEWORD(2,2),&w);struct addrinfo hints={0},*a=NULL;hints.ai_family=AF_INET;hints.ai_socktype=SOCK_STREAM;
 if(getaddrinfo(host6,"443",&hints,&a))return 7;
 fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
 if(connect(fd,a->ai_addr,a->ai_addrlen))return 8;
 unsigned char seed[48];if(BCryptGenRandom(NULL,seed,sizeof seed,BCRYPT_USE_SYSTEM_PREFERRED_RNG))return 9;
 time_t now=time(0);int r=download(0,719528+now/86400,now%86400,seed);
 closesocket(fd);freeaddrinfo(a);
 printf("TLS test %d, %.16s, titles %u\n",r,response,count);return r;
}
int main(void){
 if(target6("https://test-streams.mux.dev/x36xhzz/url_6/193039199_mp4_h264_aac_hq_7.m3u8",2))return 13;
 int r=check();printf("result=%d HTTP=%d bytes=%u VOD=%d\n",r,http12,len6,!!strstr((char*)block6,"#EXT-X-ENDLIST"));return r;
}
