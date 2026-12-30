static char form25[140];
static int prepare25(const char *url,const char *html){
 if(!strstr(html,"action=\"/dl\"")||!strstr(html,"name=\"op\" value=\"embed\"")||!strstr(html,"name=\"file_code\""))return 0;
 const char *p=url,*a=url;while(*p&&*p!='?'&&*p!='#'){if(*p=='/'||*p=='-')a=p+1;p++;}
 if(p-a>5&&!memcmp(p-5,".html",5))p-=5;
 if(p-a<5||p-a>64)return 0;
 for(const char *b=a;b<p;b++)if(!((*b>='a'&&*b<='z')||(*b>='A'&&*b<='Z')||(*b>='0'&&*b<='9')||*b=='_'))return 0;
 char *d=add(form25,"op=embed&file_code=");memcpy(d,a,p-a);add(d+(p-a),"&auto=1&referer=");
 return 1;
}
