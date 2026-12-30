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
static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}
#include "tube8.h"
#include "upbolt17.h"
int main(int argc,char**argv){
 if(argc!=2||target6(argv[1],0))return 13;
 post=!!strstr(path,"getEpisodes");
 int r=check();if(r)return r;
 if(post){parse_episodes();printf("episodes=%u\n",en);}else details5();
 for(int i=0;i<MAX_BR17;i++){
 char *url=providers[0][i];if(!*url)break;
 if(source17(url)!=6)continue;
 char master[512];
 if(target6(url,2)||check()||!upbolt17((char*)block6,master))return 21;
 if(target6(master,2)||check())return 22;
 int n=variants8((char*)block6,master);printf("variants=%d\n",n);
 if(!n||target6(modes8[0].uri,2)||check())return 23;
 char *s=(char*)block6;int seg=0;
 if(!strstr(s,"#EXT-X-ENDLIST")||strstr(s,"#EXT-X-KEY")||strstr(s,"#EXT-X-MAP")||strstr(s,"#EXT-X-BYTERANGE")||len6>=524288)return 24;
 while(*s){char *l=line6(&s);if(!*l||*l=='#')continue;
 char addr[512];if(!absolute6(addr,l,modes8[0].uri)||target6(addr,2))return 25;seg++;}
 printf("VOD bytes=%u segments=%d\n",len6,seg);return seg?0:26;
 }
 puts("No Upbolt");return 16;
}
