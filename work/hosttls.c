#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <time.h>
#include <bcrypt.h>
static SOCKET fd;
static int reader(void *p,unsigned char *b,size_t n){int r=recv(fd,(char*)b,n,0);return r>0?r:-1;}
static int writer(void *p,const unsigned char *b,size_t n){int r=send(fd,(char*)b,n,0);return r>0?r:-1;}
#include "title/tls.h"
int main(){
 WSADATA w;WSAStartup(MAKEWORD(2,2),&w);struct addrinfo hints={0},*a=NULL;hints.ai_family=AF_INET;hints.ai_socktype=SOCK_STREAM;
 if(getaddrinfo(SERVER,"443",&hints,&a))return 7;
 fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
 if(connect(fd,a->ai_addr,a->ai_addrlen))return 8;
 unsigned char seed[48];if(BCryptGenRandom(NULL,seed,sizeof seed,BCRYPT_USE_SYSTEM_PREFERRED_RNG))return 9;
 time_t now=time(0);int r=download(0,719528+now/86400,now%86400,seed);
 if(!r)r=parse_titles();
 printf("TLS test %d, %.16s, titles %u\n",r,response,count);return r;
}
