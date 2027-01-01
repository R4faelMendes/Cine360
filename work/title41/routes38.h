// Read public player configuration as data. Never execute remote scripts.
#define POB38 "https://www.pobreflixtv.poker"
#define NET38 "https://netmirror.ltd"
#define BOX38 POB38 "/index.php?app=videobox&module=video&controller=view&do="
#define CINE_MIX38
#include "pack21.h"
#undef CINE_MIX38
static int token38(char c){return word21(c)||c=='-'||c=='.'||c=='~';}
static char *field38(char *p,const char *key,char *dst,unsigned cap){
 *dst=0;p=find5(p,key);if(!p)return NULL;
 unsigned i=0;
 while(*p&&*p!='"'){
  unsigned c=(unsigned char)*p++;
  if(c=='\\'){
   c=(unsigned char)*p++;
   if(c=='u'){
    unsigned n=0;
    for(int j=0;j<4;j++){
     unsigned x=(unsigned char)*p++;
     if(x>='0'&&x<='9')x-='0';
     else if((x|32)>='a'&&(x|32)<='f')x=(x|32)-'a'+10;
     else return NULL;
     n=n*16+x;
    }
    if(n>=128&&n<2048){if(i+2>=cap)return NULL;dst[i++]=(char)(192+(n>>6));c=128+(n&63);}
    else c=n>=2048?' ':n;
   }else if(c!='"'&&c!='/'&&c!='\\')return NULL;
  }
  if(i+1>=cap||c<32)return NULL;
  dst[i++]=(char)c;
 }
 if(*p!='"')return NULL;dst[i]=0;return p+1;
}
static int mixCode38(char *body,char *code){
 char values[1200];
 if(!field38(body,"\"servers_dub\":\"",values,sizeof values))return 0;
 for(char *s=values;s&&*s;){
  if(prefix6(s,"mixdrop=")){
   s+=8;unsigned n=0;
   while(word21(s[n])||s[n]=='-')n++;
   if(n<6||n>48||(s[n]&&s[n]!='&'))return 0;
   memcpy(code,s,n);code[n]=0;return 1;
  }
  s=strchr(s,'&');if(s){s++;if(prefix6(s,"amp;"))s+=4;}
 }
 return 0;
}
static char *location38(void){
 char *end=strstr(response,"\r\n\r\n");if(!end)return NULL;
 for(char *q=response;q<end;q++)if(*q=='\n'){
  char *s=q+1;const char *k="location:";
  while(*k&&*s&&(*s|32)==*k){s++;k++;}
  if(!*k){while(*s==' ')s++;return s;}
 }
 return NULL;
}
static int mix38(unsigned id,char *out){
 char url[512],code[50];*out=0;
 num(add(url,BOX38 "playerData&id="),id);
 int r=load6(url,2);event12("PobreFlix player",r);
 if(r)return r;
 if(len6>131072||!mixCode38((char*)block6,code))return 16;
 if(keys()&0x2000)return 0;
 add(add(url,"https://mixdrop.st/e/"),code);r=load6(url,2);
 if(r&&(http12==301||http12==302||http12==307||http12==308)){
  char *location=location38();
  add(add(url,"https://mixdroop.net/e/"),code);
  if(!location||!prefix6(location,url)||location[strlen(url)]!='\r')return 13;
  if(keys()&0x2000)return 0;
  r=load6(url,2);
 }
 event12("MixDrop embed",r);
 if(r)return r;
 if(len6>524288||!source21((char*)block6,out)||!mixMedia38(out))return 16;
 return 0;
}
// Use only the same site's public player. Do not follow arbitrary iframe,
// third-party redirects, browser-only sources or encrypted streams.
static char playPath38[340];

static int netPage38(const char *slug){
 char url[384];playPath38[0]=0;
 if(!prefix6(slug,"/title/")||strlen(slug)>240)return 16;
 add(add(url,NET38),slug);
 int r=load6(url,2);event12("NetMirror listing",r);
 if(r)return r;
 char *p=find5((char*)block6,"href=\"/play/");
 if(!p||len6>2097152)return 16;
 char *q=add(playPath38,"/play/");
 while(*p&&*p!='"'&&q-playPath38<330){
  if(prefix6(p,"&amp;")){*q++='&';p+=5;}
  else *q++=*p++;
 }
 *q=0;if(*p!='"'){playPath38[0]=0;return 13;}
 return 0;
}
static int netFile38(char *json,char *out){
 char path38[490],mode[24],language[18];
 // Require an explicit playback audio language. data-lang and captions do not qualify.
 if(!field38(json,"\"audioLanguage\":\"",language,sizeof language)||
    (strcmp(language,"pt-BR")&&strcmp(language,"pt-br")&&strcmp(language,"por")&&strcmp(language,"pt")))return 38;
 if(!field38(json,"\"mode\":\"",mode,sizeof mode))return 16;
 const char *key=!strcmp(mode,"hls")?"\"m3u8\":\"":!strcmp(mode,"proxy")?"\"mp4\":\"":NULL;
 if(!key||!field38(json,key,path38,sizeof path38))return 16;
 if(!absolute6(out,path38,NET38 "/")||!netMedia38(out)||!supported6(out))return 13;
 return 0;
}
static int net38(const char *slug,unsigned season,unsigned ep,char *out){
 char url[590],et[180];*out=0;
 if(!*playPath38){int rc=netPage38(slug);if(rc)return rc;}
 char *p=add(add(url,NET38),playPath38);
 if(season)num(add(num(add(p,"&se="),season),"&ep="),ep);
 if(keys()&0x2000)return 0;
 int r=load6(url,2);
 if(r&&(http12==301||http12==302||http12==307||http12==308)){
  char *loc=location38();if(!loc||!prefix6(loc,"/watch-tmdb/"))return 13;
  char *stop=strchr(loc,'\r');if(!stop||stop-loc>260)return 13;
  copy5(add(url,NET38),loc,261,'\r');
  if(keys()&0x2000)return 0;
  r=load6(url,2);
 }
 event12("NetMirror player",r);if(r)return r;
 char *page=(char*)block6;
 if(len6>2097152||!field38(page,"data-et=\"",et,sizeof et)||!*et)return 16;
 for(p=et;*p;p++)if(!token38(*p))return 13;
 p=find5(page,"data-tmdbid=\"");if(!p||!digits(p))return 16;
 p=num(add(url,NET38 "/api/embed-tmdb/"),digits(p));
 p=num(add(p,season?"?type=tv&se=":"?type=movie&se="),season?season:1);
 p=num(add(p,"&ep="),ep?ep:1);add(add(p,"&et="),et);
 if(keys()&0x2000)return 0;
 r=load6(url,2);event12("NetMirror source",r);
 return r?r:len6>524288?16:netFile38((char*)block6,out);
}
