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
 struct addrinfo *it=a;int ok=0;for(int k=0;it&&k<3;k++,it=it->ai_next){fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
 if(!connect(fd,it->ai_addr,it->ai_addrlen)){ok=1;break;}printf("connect error=%d host=%s\n",WSAGetLastError(),host6);closesocket(fd);}if(!ok){freeaddrinfo(a);return 8;}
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
#include "nest25.h"

#include "pack21.h"
int main(int argc,char **argv){
 if(argc==3){FILE*f=fopen(argv[2],"rb");if(!f)return 1;char url[512];size_t n=fread(block6,1,200000,f);fclose(f);block6[n]=0;printf("local=%d\n",source21((char*)block6,url));return 0;}if(argc<2||target6(argv[1],0))return 13;
 post=!!strstr(path,"getEpisodes");int r=check();if(r)return r;
 if(post)parse_episodes();else details5();
 printf("episodes=%u\n",en);
 char seen[64][80];int used=0;
 for(unsigned e=0;e<(post?en:1);e++)for(int i=0;i<MAX_BR17;i++){
 char *u=providers[e][i];if(!*u)break;
 char h[80];copy5(h,u+8,78,'/');int j=0;while(j<used&&strcmp(seen[j],h))j++;
 if(j!=used||used==64)continue;
 add(seen[used++],h);printf("episode=%u source=%s direct=%d\n",epnum[e],h,supported6(u));
 if((!strcmp(h,"jodwish.com")||!strcmp(h,"vidnest.live")||!strcmp(h,"vidnest.io"))&&!target6(u,2)&&!check()){
 if(strstr(h,"vidnest")&&prepare25(u,(char*)block6)){
 add(path,"/dl");post=2;int err=check();post=0;
 printf("embed status=%d err=%d\n",http12,err);if(err)continue;
 char dest[512];int parsed=parse25((char*)block6,u,dest);
 printf("Vidnest parsed=%d host=%s HLS=%d mp4=%d\n",parsed,host6,!!strstr(path,".m3u8"),!!strstr(path,".mp4"));if(parsed){
 post=3;int rc=check();post=0;printf("HEAD result=%d type=%d\n",rc,rc?0:type25(response));
 }
 continue;}printf("body=%u hls=%d video=%d iframe=%d packed=%d\n",len6,!!strstr((char*)block6,".m3u8"),!!strstr((char*)block6,"<video"),!!strstr((char*)block6,"<iframe"),!!strstr((char*)block6,"eval(function"));char url[512];if(source21((char*)block6,url)){
 printf("extracted host=%s HLS=%d\n",host6,!!strstr(url,".m3u8"));
 if(strstr(url,".m3u8")&&!target6(url,2)&&!check()){
 char *p=(char*)block6;char *scan=p;while((scan=find5(scan,"#EXT-X-STREAM-INF:"))){char meta[180];copy5(meta,scan,178,10);printf("variant %.125s\n",meta);}int v=variants8(p,url);printf("variants=%d\n",v);
 if(v&&!target6(modes8[0].uri,2)&&!check()){
 p=(char*)block6;printf("size=%u end=%d key=%d map=%d\n",len6,!!strstr(p,"#EXT-X-ENDLIST"),!!strstr(p,"#EXT-X-KEY"),!!strstr(p,"#EXT-X-MAP"));
 int n=0;while(*p){char *l=line6(&p),a[512];if(!*l||*l=='#')continue;
 if(!absolute6(a,l,modes8[0].uri)||target6(a,2))return 25;n++;}
 printf("segments=%d\n",n);
 }}

 }else puts("no media");
 }
 }
 return 0;
}
