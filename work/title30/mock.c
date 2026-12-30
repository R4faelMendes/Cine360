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
#define TEST_TRANSPORT
#include "tls.h"
static int simulate5(void);
static int fixture8(void);
static int check(){if(!strcmp(host6,"fixture.invalid"))return fixture8();if(range_mode==1)return simulate5();
 WSADATA w;WSAStartup(MAKEWORD(2,2),&w);struct addrinfo hints={0},*a=NULL;hints.ai_family=AF_INET;hints.ai_socktype=SOCK_STREAM;
 if(getaddrinfo(host6,"443",&hints,&a))return 7;
 fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
 if(connect(fd,a->ai_addr,a->ai_addrlen))return 8;
 unsigned char seed[48];if(BCryptGenRandom(NULL,seed,sizeof seed,BCRYPT_USE_SYSTEM_PREFERRED_RNG))return 9;
 time_t now=time(0);int r=download(0,719528+now/86400,now%86400,seed);
 closesocket(fd);freeaddrinfo(a);
 printf("TLS test %d, %.16s, titles %u\n",r,response,count);return r;
}
typedef unsigned U;typedef unsigned short W;
static U frames;
void KeQuerySystemTime(unsigned long long *t){static unsigned long long v;*t=v+=100000;}
void pause_ms(int ms){}
#include "mock.h"
#include "remote.h"
#include "hls.h"
#include "ui29legacy.h"
#include "jsview11.h"
int XAudioRegisterRenderDriverClient(void *v,void **h){*h=v;return 0;}
int XAudioUnregisterRenderDriverClient(void *v){return 0;}
int XAudioSubmitRenderDriverFrame(void *v,const float *p){return 0;}
U XamInputGetState(U i,U a,void*p){for(int j=0;j<4;j++)tick(NULL);return 0;}
U CreateFileA(const char *n,U a,U b,void*c,U d,U e,U f){return 0;}
int NtClose(U n){return 0;}
int NtQueryInformationFile(U n,U *b,void *c,U d,U e){return 1;}
int NtReadFile(U f,U a,U b,U c,U*d,void*e,U n,int64_t*m){return 1;}
void draw_display(U*p,U w,U h){}
static void save5(const char *file){display5();FILE *f=fopen(file,"wb");fwrite(frame,1,sizeof frame,f);fclose(f);}
static unsigned char wire[35000];static unsigned head5,end5,parts;
static int simulated_read(br_sslio_context*io,void *dst,size_t n){
 if(io)return br_sslio_read(io,dst,n);
 if(n>1213)n=1213;if(n>end5-head5)n=end5-head5;memcpy(dst,wire+head5,n);head5+=n;return n;
}
static int simulate5(void){
 if(offset5>=sizeof demo||parts++>200)return 11;
 unsigned n=sizeof demo-offset5;if(n>32768)n=32768;
 head5=0;end5=sprintf((char*)wire,"HTTP/1.1 206 Partial Content\r\nContent-Length: %u\r\nContent-Range: bytes %u-%u/%u\r\n\r\n",n,offset5,offset5+n-1,(unsigned)sizeof demo);
 memcpy(wire+end5,demo+offset5,n);end5+=n;
 return read_reply(NULL);
}
static int failed8;
static int fixture8(void){
 const char *t=NULL;
 if(!strcmp(path,"/master.m3u8"))t="#EXTM3U\n#EXT-X-STREAM-INF:BANDWIDTH=1,RESOLUTION=1920x1080\nbad.m3u8\n#EXT-X-STREAM-INF:BANDWIDTH=90,RESOLUTION=320x240,CODECS=\"avc1.42001e,mp4a.40.2\"\n#comment\nfail.m3u8\n#EXT-X-STREAM-INF:BANDWIDTH=100,RESOLUTION=320x240,CODECS=\"avc1.42001e,mp4a.40.2\"\nok.m3u8\n";
 else if(!strcmp(path,"/fail.m3u8")){failed8++;http12=403;return 14;}
 else if(!strcmp(path,"/ok.m3u8"))t="#EXTM3U\n#EXTINF:2,\none.ts\n#EXT-X-ENDLIST\n";
 else if(!strcmp(path,"/one.ts")){memcpy(block6,part0,sizeof part0);len6=sizeof part0;return 0;}
 else return 14;
 len6=strlen(t);memcpy(block6,t,len6+1);return 0;
}
int main(){
 char out12[512];if(script11("<video id=v></video><script>Promise.resolve(1).then(x=>document.querySelector(\x27#v\x27).src=\x27/a.mp4\x27)</script>","https://fixture.invalid/",out12)!=1||strcmp(out12,"/a.mp4"))return 42;
 puts("QuickJS Promise DOM OK");
 if(script11("<video id=v></video><script>fetch(\x27https://other.invalid/one.ts\x27).catch(()=>$(\x27#v\x27).attr(\x27src\x27,\x27/blocked.mp4\x27))</script>","https://fixture.invalid/",out12)!=1||strcmp(out12,"/blocked.mp4"))return 43;
 puts("Cross-origin rejected OK"); add(host6,"fixture.invalid");
 if(!teststream13(1)||play13()||!frames)return 20;printf("Offline MSE frames %u bytes %u\n",frames,used13);frames=0;
 if(parse10("https://fixture.invalid/test","<title>Teste</title><video id=player></video><script>document.getElementById(\x27player\x27).src=\x27/a.mp4\x27;</script><iframe src=/catalog></iframe><a href=\x27javascript:bad()\x27>Bad</a>")||web10.n!=2||strcmp(web10.links[1].url,"https://fixture.invalid/a.mp4"))return 21;
 if(parse10("https://fixture.invalid/test","<iframe src=\x27https://other.invalid/path\x27></iframe>")||web10.n)return 22;
 puts("browser OK");
 int col=2;if(grid8(2,5,2,&col)!=4||grid8(4,5,1,&col)!=2)return 10;
 char chunk[]="3\r\nABC\r\n2\r\nDE\r\n0\r\n\r\n";memcpy(block6,chunk,sizeof chunk);
 if(unchunk8(sizeof chunk-1)||len6!=5||memcmp(block6,"ABCDE",5))return 11;
 memcpy(block6,chunk,sizeof chunk);if(!unchunk8(sizeof chunk-4))return 12;
 int h=hls6("https://fixture.invalid/master.m3u8",0);
 printf("grid,chunk OK. HLS fallback %d status %d frames %u audio %u\n",failed8,h,frames,queued);
 if(h||failed8!=1||!frames||!queued)return 13;

 add(host6,SERVER);add(path,"/");frames=0;Media m={0,demo,sizeof demo};if(play_media(&m))return 38;
 printf("demo frames=%u audio=%u %s\n",frames,queued,note);
 frames=0;char sample[]="<video><source src=\x22/test.mp4\x22></video>";direct5(sample,NULL,urls[0]);int result5=remote_movie(urls[0]);printf("range status %d parts %u frames %u audio %u\n",result5,parts,frames,queued);if(result5||frames!=150||queued!=288768)return 2;
 frames=0;int sr=sample6();printf("local HLS status %d frames %u PCM %u\n",sr,frames,queued);
 // End-to-end controller test with synthetic HTTPS data only in this host harness.
 frames=queued=0;
 count=1;kind[0]=0;add(live[0],"Teste HTTPS");row=tab=ee=sn=en=0;detail=1;
 add(urls[0],"https://fixture.invalid/ok.m3u8");
 input29(0x1000);
 if(!frames||!queued)return 51;
 printf("A -> HLS frames=%u PCM=%u\n",frames,queued);
 input29(0x2000);
 if(detail||refresh29()||!count||!entries())return 52;
 printf("API entries=%u films=%d\n",count,entries());
 save5("work/home29.raw");input29(0x1000);
 if(!detail)return 53;
 printf("Movie sources=%s\n",providers[0][0][0]?"yes":"no");
 save5("work/movie29.raw");input29(0x2000);input29(512);
 if(tab!=1||!entries())return 54;
 for(row=0;row<entries()&&row<3;row++){
  input29(0x1000);
  if(detail&&sn&&en)break;
  if(detail)input29(0x2000);
 }
 if(!detail||!sn||!en)return 55;
 printf("Series seasons=%u episodes=%u\n",sn,en);save5("work/series29.raw");
 input29(0x8000);printf("Picked source %d\n",select9);
 input29(0x4000);if(select9)return 56;
 return 0;
}
