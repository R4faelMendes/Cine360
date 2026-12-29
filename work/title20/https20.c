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
 if(getaddrinfo(host6,"443",&hints,&a)){puts("DNS error");return 7;}
 fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
 if(connect(fd,a->ai_addr,a->ai_addrlen))return 8;
 unsigned char seed[48];if(BCryptGenRandom(NULL,seed,sizeof seed,BCRYPT_USE_SYSTEM_PREFERRED_RNG))return 9;
 time_t now=time(0);int r=download(0,719528+now/86400,now%86400,seed);
 closesocket(fd);freeaddrinfo(a);
 if(http12==302){char *p=find5(response,"Location: ");if(!p)p=find5(response,"location: ");if(p){char a[80];copy5(a,p+8,78,47);printf("redirect host %.60s\n",a);}}printf("TLS test %d, %.16s, titles %u\n",r,response,count);return r;
}
static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}
#include "tube8.h"
#include "upbolt17.h"

int main(int argc,char **argv){
 if(argc<2||target6(argv[1],0))return 13;
 post=!!strstr(path,"getEpisodes");int r=check();if(r)return r;
 if(post)parse_episodes();else details5();
 printf("episodes=%u\n",en);
 char seen[64][80];int used=0;
 for(unsigned e=0;e<(post?en:1);e++)for(int i=0;i<MAX_BR17;i++){
 char *u=providers[e][i];if(!*u)break;
 char h[80];copy5(h,u+8,78,'/');int j=0;while(j<used&&strcmp(seen[j],h))j++;
 if(j!=used||used==64)continue;
 add(seen[used++],h);printf("source=%s direct=%d\n",h,supported6(u));
 if(!strcmp(h,"jodwish.com")&&!target6(u,2)&&!check()){
 char *s=(char*)block6;printf("size=%u HLS=%d MP4=%d iframe=%d video=%d\n",len6,!!strstr(s,".m3u8"),!!strstr(s,".mp4"),!!strstr(s,"<iframe"),!!strstr(s,"<video"));
 }
 }
 return 0;
}
