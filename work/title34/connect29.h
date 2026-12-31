// Native XAM TCP transport for HTTPS only. See XSDK src/socket.c and
// Tube360 STARTUP-DIAGNOSTICS.md. All connections still use verified BearSSL.
typedef struct {U count;int sockets[64];} Fd29;
typedef struct {int seconds,microseconds;} Time29;
extern int NetDll_WSAGetLastError(void);
extern int NetDll_ioctlsocket(U,int,U,U*);
extern int NetDll_select(U,int,Fd29*,Fd29*,Fd29*,const Time29*);
extern U NetDll_XNetGetTitleXnAddr(U,void*);
static int netError29;
static void trace29(const char *step,int code){
 char line[96];char *p=add(add(line,"NET "),step);
 if(code<0)p=add(p," -");else p=add(p," ");
 add(num(p,code<0?0u-(U)code:(U)code),"\r\n");log6(line);
}
static int startNet29(void){
 #ifdef CINE_WORKER31
 return 0; // The foreground has already initialized XNet and WSA.
#else
 static U wsa[256];static int xnet,started;
 if(started)return 0;
 if(!xnet){
  // XNetStartupParams, explicit receive window for streaming.
  static unsigned char limits[13]={13,0,8,8,63,16};
  int r=NetDll_XNetStartup(1,limits);
  if(r){trace29("XNetStartup",r);r=NetDll_XNetStartup(1,NULL);}
  if(r){trace29("XNet fallback",r);netError29=r;return 6;}
  xnet=1;
 }
 int r=NetDll_WSAStartup(1,0x202,wsa);
 if(r){trace29("WSAStartup",r);netError29=r;return 6;}
 started=1;
 U address[9]={0},state=0;
 for(int n=0;n<60;n++){
  state=NetDll_XNetGetTitleXnAddr(1,address);
  if(state||address[0])break;
  pause_ms(50);
 }
 trace29("XNet state",(int)state);
 return 0;
#endif
}
static int dial29(int fd,U addr[4]){
 const int on=1,timeout=8000;
 static int logged;
 // XAM needs a standard Internet socket to talk to a non-Xbox-Live HTTPS server.
 if(NetDll_setsockopt(1,fd,65535,0x5801,&on,4)){
  int e=NetDll_WSAGetLastError();
  if(e!=10042&&e!=10045)return e?e:8;
  if(!logged)trace29("socket option unsupported",e);
 }else if(!logged)trace29("Internet socket",0);
 logged=1;
 if(NetDll_setsockopt(1,fd,65535,0x1005,&timeout,4)||
    NetDll_setsockopt(1,fd,65535,0x1006,&timeout,4)){
  int e=NetDll_WSAGetLastError();return e?e:8;
 }
 U nb=1;
 if(NetDll_ioctlsocket(1,fd,0x8004667e,&nb)){
  int e=NetDll_WSAGetLastError();return e?e:8;
 }
 if(NetDll_connect(1,fd,addr,16)){
  int e=NetDll_WSAGetLastError();
  // Xenia can collapse WSAEWOULDBLOCK to ERROR_GEN_FAILURE (31).
  // Require write readiness and no exception in either case.
  if(e!=31&&e!=10035&&e!=10036&&e!=10037)return e?e:8;
  Fd29 output={1,{fd}},failed={1,{fd}};
  Time29 wait={6,0};
  int n=NetDll_select(1,0,NULL,&output,&failed,&wait);
  if(n<0){e=NetDll_WSAGetLastError();return e?e:8;}
  if(!n)return 10060;
  if(failed.count||!output.count)return 8;
 }
 nb=0;
 if(NetDll_ioctlsocket(1,fd,0x8004667e,&nb)){
  int e=NetDll_WSAGetLastError();return e?e:8;
 }
 return 0;
}
static int https29(U ip){
 int fd=NetDll_socket(1,2,1,6);
 if(fd==-1){netError29=NetDll_WSAGetLastError();trace29("socket",netError29);return 8;}
 U addr[4]={0x000201bb,ip,0,0}; // big endian AF_INET + HTTPS port
 int result=8;
 netError29=dial29(fd,addr);
 if(netError29)trace29("TCP",netError29);
 else{
  unsigned long long t;unsigned char seed[48];XeCryptRandom(seed,48);KeQuerySystemTime(&t);
  unsigned long long sec=t/10000000ULL;
  result=download(fd,584754+(U)(sec/86400),(U)(sec%86400),seed);
  if(result>=100)trace29("TLS",result-100);
 }
#ifdef CINE_WORKER31
 if(fd==coverSocket31)return result;
#endif
 NetDll_closesocket(1,fd);
 return result;
}
#include "doh29.h"
static U dnsHttps29(U *second){
 // Use only when native XNet has no implementation or times out.
 char domain[sizeof host6],original[sizeof path];
 if(!strchr(host6,'.'))return 0;
 for(const char *c=host6;*c;c++){
  if(!((*c>='a'&&*c<='z')||(*c>='0'&&*c<='9')||*c=='.'||*c=='-'))return 0;
 }
 int mode=range_mode,method=post;
 add(domain,host6);add(original,path);
 add(host6,"dns.google");post=range_mode=0;
 add(add(path,"/resolve?type=A&edns_client_subnet=0.0.0.0%2F0&name="),domain);
 int r=https29(0x08080808);
 U ip=r?0:answers29(find5(response,"\r\n\r\n"),second);
 trace29("DNS HTTPS",r?r:ip?0:7);
 add(host6,domain);add(path,original);post=method;range_mode=mode;http12=0;
 response[0]=0;
 return ip;
}
static int check(void){
 http12=netError29=0;
 if(startNet29())return 6;
 U ip=cached25(host6,now()),second=0;int cached=ip!=0;
retry29:
 if(!ip){
  DNS *dns=NULL;
  int r=NetDll_XNetDnsLookup(1,host6,0,&dns);
  if(r||!dns){netError29=r;trace29("DNS start",r);return 7;}
  int elapsed=0;
  for(;elapsed<250&&dns->status!=0&&dns->status!=1;elapsed++)pause_ms(20);
  int status=dns->status;
  __asm__ volatile("sync" ::: "memory");
  ip=(!status&&dns->count)?dns->ip[0]:0;
  if(ip&&dns->count>1&&dns->ip[1]!=ip)second=dns->ip[1];
  NetDll_XNetDnsRelease(1,dns);
  if(!ip){
   netError29=status;trace29("DNS",status);
   if(status==1||elapsed==250)ip=dnsHttps29(&second);
   if(!ip)return 7;
  }
  remember25(host6,ip,now());
 }
connect29: ;
 int result=https29(ip);
 if((result==8||result>=100)&&second&&!http12&&!post){
  ip=second;second=0;remember25(host6,ip,now());goto connect29;
 }
 if(result==8||result>=100){
  remember25(host6,0,0);
  if(cached&&!post){cached=0;ip=0;goto retry29;}
 }
 return result;
}
