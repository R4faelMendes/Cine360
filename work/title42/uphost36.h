// Keep the MegaFlix parser limited to Upbolt. Other sources have their own entry points.
static int host38(const char *s,const char *domain,int size){
 if(!s||!prefix6(s,"https://"))return 0;
 const char *host=s+8,*p=host;
 unsigned label=0;
 for(;*p&&*p!='/';p++){
  char c=*p;
  if(c=='.'){if(!label||p[-1]=='-')return 0;label=0;continue;}
  if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||(c=='-'&&label))||++label>63)return 0;
 }
 if(*p!='/'||!p[1]||p[1]=='?'||p[1]=='#'||p-host>150||p-host<size||
    !prefix6(p-size,domain)||(p-host>size&&p[-size-1]!='.'))return 0;
 for(;*p;p++)if((unsigned char)*p<=32||*p=='\\'||*p=='#')return 0;
 return 1;
}
static int source17(const char *s){return host38(s,"upbolt.to/",9)?6:0;}
static int __attribute__((unused)) netMedia38(const char *s){
 return s&&prefix6(s,"https://netmirror.ltd/")&&host38(s,"netmirror.ltd/",13);
}
// The Vidmoly player publishes short-lived HLS manifests on HTTPS.
// A media host is never accepted as a catalog or HTML player origin.
static int __attribute__((unused)) vidCdn41(const char *s){
 if(!s||!prefix6(s,"https://prx-")||!host38(s,"vmptp.online/",12)||strlen(s)>500||strstr(s,".."))return 0;
 const char *q=s;while(*q&&*q!='?')q++;
 return (q-s>5&&!memcmp(q-5,".m3u8",5))||(q-s>3&&!memcmp(q-3,".ts",3));
}
static int __attribute__((unused)) segment38(const char *s){return source17(s)==6||netMedia38(s)||vidCdn41(s);}
static int __attribute__((unused)) mixMedia38(const char *s){
 if(!host38(s,"mxcontent.net/",13)||strlen(s)>500)return 0;
 const char *q=s;while(*q&&*q!='?')q++;
 return q-s>=4&&!memcmp(q-4,".mp4",4);
}
// Public MP4 links and thumbnails from TV Câmara. Match the complete origin.
static int __attribute__((unused)) camMedia39(const char *s){
 if(!s||(!prefix6(s,"https://imagem.camara.leg.br/internet/midias/TV/")&&
         !prefix6(s,"https://imagem.camara.leg.br/internet/midias/Tv/")&&
         !prefix6(s,"https://imagem.camara.leg.br/internet/midias/tv/")))return 0;
 unsigned n=(unsigned)strlen(s);
 return n<460&&!strstr(s,"..")&&!strchr(s,'?')&&
        (!strcmp(s+n-4,".mp4")||!strcmp(s+n-4,".MP4"))&&host38(s,"imagem.camara.leg.br/",20);
}
static int __attribute__((unused)) minas39(const char *s){
 const char *base="https://mediaserver.almg.gov.br/acervo/";
 if(!s||!prefix6(s,base))return 0;
 const char *id=s+strlen(base);
 return !strcmp(id,"299/385/1299385.mp4")||!strcmp(id,"472/16/2472016.mp4");
}
static int __attribute__((unused)) rangeSource39(const char *s){
 return camMedia39(s)||minas39(s)||mixMedia38(s)||segment38(s);
}
