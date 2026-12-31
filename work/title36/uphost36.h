// Only accept Upbolt embeds and its delivery subdomains.
static int source17(const char *s){
 if(!s||!prefix6(s,"https://"))return 0;
 const char *host=s+8,*p=host;
 unsigned label=0;
 for(;*p&&*p!='/';p++){
  char c=*p;
  if(c=='.'){if(!label||p[-1]=='-')return 0;label=0;continue;}
  if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||(c=='-'&&label))||++label>63)return 0;
 }
 if(*p!='/'||!p[1]||p[1]=='?'||p[1]=='#'||p-host>150||p-host<9||
    !prefix6(p-9,"upbolt.to/")||(p-host>9&&p[-10]!='.'))return 0;
 for(;*p;p++)if((unsigned char)*p<=32||*p=='\\'||*p=='#')return 0;
 return 6;
}
