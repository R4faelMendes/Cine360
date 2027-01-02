static int http12;
static char path[640]="/desktop/1.2.2/?page=home";
static int post,range_mode;
static unsigned offset5,media_length,loaded5;
#define CHUNK 2097152
#define OPEN_BYTES40 (CHUNK/2)
// Read just the startup window. The worker continues at the real end of
// this response with full-size ranges, even for a short CDN reply.
static unsigned requestBytes40(void){
 return !media_length&&!offset5?OPEN_BYTES40:CHUNK;
}
static unsigned char slot39[CHUNK] __attribute__((aligned(128)));
static unsigned char *range_data=slot39;
static char *add(char *d,const char *s){while(*s)*d++=*s++;*d=0;return d;}
static char *num(char *d,unsigned v){if(v>=10)d=num(d,v/10);*d++=48+v%10;*d=0;return d;}
static unsigned digits(const char *p){unsigned n=0;while(*p>='0'&&*p<='9'){if(n>429496728)return 0;n=n*10+*p++-48;}return n;}
static char *find5(char *p,const char *s){
 if(!p)return NULL;for(;*p;p++){const char *a=p,*b=s;while(*b&&*a==*b){a++;b++;}if(!*b)return (char*)a;}return NULL;
}
static char *copy5(char *d,char *src,int max,char stop){
 char *out=d;
 while(src&&*src&&*src!=stop&&max-->1){unsigned char c=*src++;if(c<' ')c=' ';*d++=c;}*d=0;return out;
}
#ifdef CINE_WORKER31
// Only reuse an established TLS session for the identical poster origin.
// All other requests, including DNS, keep the original close semantics.
static int closeOnly31,framed31,stream35;
static char socketHost35[sizeof host6];
static int persistent31(void){
 return !closeOnly31&&!post&&range_mode==2&&(stream35||!strcmp(host6,"image.tmdb.org"));
}
#endif
static void make_req(char *req){
 char *p=add(req,post==3?"HEAD ":post?"POST ":"GET ");p=add(p,path);
#ifdef CINE_WORKER31
 if(persistent31()){
  add(add(add(p," HTTP/1.1\r\nHost: "),host6),"\r\nUser-Agent: Cine360/0.42\r\nAccept-Encoding: identity\r\nConnection: keep-alive\r\n\r\n");
  return;
 }
#endif
 p=add(add(add(p," HTTP/1.0\r\nHost: "),host6),"\r\nUser-Agent: Cine360/0.42\r\nAccept-Encoding: identity\r\nConnection: close\r\n");
 if(!strcmp(host6,"www.pobreflixtv.poker")&&strstr(path,"/index.php?app=videobox&")==path)
  p=add(p,"X-Requested-With: XMLHttpRequest\r\nAccept: application/json\r\n");
 if(range_mode==1){p=num(add(p,"Range: bytes="),offset5);p=num(add(p,"-"),offset5+requestBytes40()-1);p=add(p,"\r\n");}
 if(post==1)add(p,"Content-Type: application/x-www-form-urlencoded\r\nContent-Length: 19\r\n\r\nuserEpisodes=%5B%5D");
 else add(p,"\r\n");
}
#ifdef TEST_TRANSPORT
static int simulated_read(br_sslio_context*,void*,size_t);
#define br_sslio_read simulated_read
#endif
#include "transport.h"
static int read_reply(br_sslio_context *io){
 http12=0;unsigned n=0;response[0]=0;
 while(n<sizeof response-1){
 int r=br_sslio_read(io,response+n,sizeof response-1-n);if(r<=0)break;n+=r;response[n]=0;
 if(range_mode&&find5(response,"\r\n\r\n"))break;
 }
 if(n>=12&&prefix6(response,"HTTP/"))http12=digits(response+9);
 if(range_mode==2)return body6(io,n);
 if(!range_mode)return n>=12&&!memcmp(response+9,"200",3)?0:4;
 char *data=find5(response,"\r\n\r\n");
 if(!data||n<12||memcmp(response+9,"206",3))return 11;
 for(char *p=response;p<data;p++)if(*p>='A'&&*p<='Z')*p+=32;
 char *cr=find5(response,"content-range: bytes ");
 char *len=find5(response,"content-length: ");
 char *full=find5(cr,"/");
 if(!cr||cr>=data||!full||full>=data||!len||len>=data||digits(cr)!=offset5)return 11;
 char *end39=find5(cr,"-");if(!end39||end39>=full)return 11;
 unsigned size=digits(full),need=digits(len);
 if(!size||size>0x7fffffff||offset5>=size||!need||need>CHUNK||need>size-offset5)return 11;
 if(media_length&&media_length!=size)return 11;
 if(digits(end39)!=offset5+need-1)return 11;
 unsigned have=n-(unsigned)(data-response);if(have>need)return 11;
 memcpy(range_data,data,have);
 while(have<need){int r=br_sslio_read(io,range_data+have,need-have);if(r<=0)return 11;have+=r;}
 loaded5=have;media_length=size;return 0;
}


#ifdef TEST_TRANSPORT
#undef br_sslio_read
#endif
