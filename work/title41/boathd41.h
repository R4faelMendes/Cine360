// Only select a Vidmoly card explicitly marked Dublado. Match its
// options-N label to the exact same HTML panel, never to a nearby iframe.
#define BOAT41 "https://redecanaishd1.boats"
#define VID41 "https://vidmoly.org/embed-"
static int vidId41(const char *p){
 for(unsigned n=0;n<12;n++,p++)if(!(*p>='a'&&*p<='z')&&!(*p>='0'&&*p<='9'))return 0;
 return prefix6(p,".html\"");
}
static int videoPage41(char *body,char *out){
 *out=0;char *a=body;
 while((a=find5(a,"href=\"#options-"))){
  char *end=strchr(a,'"');if(!end||end==a||end-a>2)continue;
  int ok=1;for(char *p=a;p!=end;p++)if(*p<'0'||*p>'9')ok=0;
  if(!ok)continue;
  char *close=strstr(end,"</a>");if(!close||close-end>900)continue;
  char *label=find5(end,"class=\"server\">");if(!label||label>=close)continue;
  while(*label==' '||*label=='\r'||*label=='\n'||*label=='\t')label++;
  if(!prefix6(label,"Vidmoly"))continue;
  label+=7;while(*label&&(*label=='-'||(unsigned char)*label<=32))label++;
  if(!prefix6(label,"Dublado"))continue;
  label+=7;while(*label&&(unsigned char)*label<=32)label++;
  if(label>close||*label!='<')continue;
  char tag[24],*p=add(tag,"id=\"options-");
  memcpy(p,a,end-a);add(p+(end-a),"\"");
  char *section=find5(body,tag);if(!section)continue;
  char *until=strstr(section,"</div>"),*frame=strstr(section,"<iframe ");
  if(!frame||!until||frame>=until||frame-section>512)continue;
  char *stop=strchr(frame,'>'),*src=find5(frame,"data-src=\"" VID41);
  if(!stop||stop>=until||!src||src>=stop||stop-src<18||!vidId41(src))continue;
  p=add(out,VID41);memcpy(p,src,12);add(p+12,".html");return 1;
 }
 return 0;
}
static int vidList41(char *page,char *out){
 char *p=page;*out=0;
 while((p=find5(p,"sources:"))){
  while(*p&&(unsigned char)*p<=32)p++;
  if(*p!='[')continue;
  char *q=find5(p,"file:");if(!q||q-p>32)continue;
  while(*q&&(unsigned char)*q<=32)q++;
  if(*q!='"'&&*q!=39)continue;
  char *end=strchr(q+1,*q);if(!end||end-q>501)continue;
  char url[512];copy5(url,q+1,sizeof url,*q);
  if(!vidCdn41(url)||!supported6(url))continue;
  add(out,url);return 1;
 }
 return 0;
}

static int slug41(char *p,char *end,char *out){
 if(!p||p>=end)return 0;
 char *s=p;
 while(p<end&&((*p>='a'&&*p<='z')||(*p>='0'&&*p<='9')||*p=='-'))p++;
 if(p==s||p-s>=128||end-p<2||*p!='/'||p[1]!='"'||*s=='-'||p[-1]=='-')return 0;
 memcpy(out,s,p-s);out[p-s]=0;return 1;
}
static int episodeLink41(const char *p,const char *slug,unsigned *season,unsigned *episode){
 if(!prefix6(p,slug))return 0;
 p+=strlen(slug);if(*p!='-')return 0;
 p++;unsigned s=0,e=0;
 if(*p=='0')return 0;
 while(*p>='0'&&*p<='9'){s=s*10+(*p++-'0');if(s>9999)return 0;}
 if(!s||*p!='x')return 0;
 p++;if(*p=='0')return 0;
 while(*p>='0'&&*p<='9'){e=e*10+(*p++-'0');if(e>99999)return 0;}
 if(!e||!prefix6(p,"/\""))return 0;
 *season=s;*episode=e;return 1;
}
