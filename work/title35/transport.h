static unsigned char backing31[12582912+64] __attribute__((aligned(128)));
static unsigned char *block6=backing31;
static unsigned len6;
#include "chunk8.h"
static int body6(br_sslio_context *io,unsigned n){
 char *p=find5(response,"\r\n\r\n");if(!p||n<12||memcmp(response+9,"200",3))return 14;
 for(char *c=response;c<p;c++)if(*c>='A'&&*c<='Z')*c+=32;
 char *ch=find5(response,"transfer-encoding: chunked");int chunks=ch&&ch<=p;
 if(find5(response,"content-encoding: gzip"))return 14;
 char *l=find5(response,"content-length: ");unsigned expected=l&&l<p?digits(l):0;
 unsigned cap=sizeof backing31-64;
#ifdef CINE_WORKER31
 if(persistent31()){
  if(!expected||expected>(stream35?cap:600000)||chunks)return 14;
  char *closing=find5(response,"\r\nconnection: close");
  char *transfer=find5(response,"\r\ntransfer-encoding:");
  char *other=find5(l,"\r\ncontent-length:");
  framed31=(!closing||closing>p)&&(!transfer||transfer>p)&&(!other||other>p);
 }
#endif
 if((chunks&&expected)||expected>cap)return 14;
 len6=n-(unsigned)(p-response);memcpy(block6,p,len6);
 while(len6<(expected?expected:cap)){
 int r=br_sslio_read(io,block6+len6,(expected?expected:cap)-len6);if(r<=0)break;len6+=r;}
 if(chunks)return unchunk8(len6);
 memset(block6+len6,0,64);
 return (!len6||len6>=cap||(expected&&expected!=len6))?14:0;
}
static int prefix6(const char *s,const char *p){while(*p)if(*s++!=*p++)return 0;return 1;}
static int absolute6(char *out,const char *s,const char *base){
 if(!s||!*s||strlen(s)>500)return 0;
 for(const char *p=s;*p;p++)if(*p<=32||*p>126||*p=='\\'||*p=='#')return 0;
 if(prefix6(s,"https://")){add(out,s);return 1;}
 if(prefix6(s,"//")){add(add(out,"https:"),s);return 1;}
 if(!base||!prefix6(base,"https://"))return 0;
 const char *slash=NULL;for(const char *p=base+8;*p&&*p!='?';p++)if(*p=='/'){slash=p;if(*s=='/')break;}
 if(!slash||slash-base+strlen(s)>508)return 0;
 unsigned n=slash-base+(*s!='/');memcpy(out,base,n);add(out+n,s);return 1;
}
static int target6(const char *src,int mode){
 if(!prefix6(src,"https://"))return 13;
 char normalized[768];if(strlen(src)>=sizeof normalized)return 13;
 add(normalized,src);for(char *x=normalized+8;*x&&*x!='/';x++)if(*x>='A'&&*x<='Z')*x+=32;
 src=normalized;
 const char *s=src+8,*p=s;int dot=0;
 for(;*p&&*p!='/';p++){
 char c=*p;if(c=='.')dot=1;
 else if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-'))return 13;
 }
 if(!dot||p-s>=155||*p!='/'||p[-1]<'a'||strlen(p)>600)return 13;
 for(const char *x=p;*x;x++)if(*x<33||*x>126||*x=='\\'||*x=='#')return 13;
 if((p-s==9&&!memcmp(s,"strmup.to",9))||(p-s>=10&&!memcmp(p-10,".strmup.to",10)))return 13;
 memcpy(host6,s,p-s);host6[p-s]=0;add(path,p);range_mode=mode;post=0;return 0;
}
