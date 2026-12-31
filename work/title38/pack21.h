#ifndef PACK21_H
#define PACK21_H
// Read a literal base-N token table. Never execute provider scripts.
static int word21(unsigned char c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_';}
static int source21(char *html,char *out){
 static char unpacked[65536],dict[32768];static char *words[1024];
 char *p=html;*out=0;
 for(int n=0;n<6&&(p=find5(p,"eval(function(p,a,c,k,e,d)"));n++){
 char *body=find5(p,"}('");if(!body)continue;
 char *end=body;while(*end&&*end!=39){if(*end==92&&end[1])end++;end++;}if(*end!=39||end[1]!=44)continue;end+=2;if(!end||end-body>32768)continue;
 unsigned base=digits(end);if(base<2||base>62)continue;
 char *cnt=find5(end,",");if(!cnt)continue;
 unsigned count=digits(cnt);if(!count||count>1024)continue;
 char *table=find5(cnt,",'");if(!table)continue;
 char *tail=find5(table,"'.split('|')");if(!tail)continue;
 int len=(int)(tail-table)-12;if(len<0||len>=32768)continue;
 memcpy(dict,table,len);dict[len]=0;
 unsigned used=1;words[0]=dict;
 for(int i=0;i<len&&used<count;i++)if(dict[i]=='|'){dict[i]=0;words[used++]=dict+i+1;}
 end-=2;unsigned w=0;
 while(body<end&&w<65535){
 if(!word21(*body)){if(*body=='\\'&&body+1<end)body++;unpacked[w++]=*body++;continue;}
 char *a=body;unsigned idx=0;
 while(body<end&&word21(*body)){
 unsigned c=(unsigned char)*body++,v=c>='a'?c-'a'+10:c=='_'?99:c>='A'?c-'A'+36:c-'0';
 idx=(v>=base||idx>=used)?used:idx*base+v;
 }
 unsigned k=(unsigned)(body-a);if(idx<used&&*words[idx]){a=words[idx];k=(unsigned)strlen(a);}
 if(k>65535-w)break;
 memcpy(unpacked+w,a,k);w+=k;
 }
 unpacked[w]=0;
#ifdef CINE_MIX38
 char *value=find5(unpacked,"MDCore.wurl=\"");
 if(value){
  char *stop=strchr(value,34);
  if(stop&&stop>value&&stop-value<490){
   *stop=0;if(absolute6(out,value,NULL)&&mixMedia38(out))return 1;
   *out=0;
  }
 }
 continue;
#else
 char *s=find5(unpacked,"links={");if(!s)s=find5(unpacked,"sources:[{");if(!s)continue;
 char *limit=strchr(s,'}');if(!limit)continue;
 while((s=find5(s,"https://"))&&s<limit){
 char *url=s-8,*b=s;
 while(b<limit&&*b!=34&&*b!=39&&*b>32&&b-url<500)b++;
 if(b==limit||b-url>=500||url[-1]!=*b)continue;
 char saved=*b;*b=0;
 char *host=s;
 while(*host&&*host!='/'){if(*host>='A'&&*host<='Z')*host+=32;host++;}
 if(supported6(url)&&!target6(url,0)){add(out,url);return 1;}
 *b=saved;
 }
#endif
 }
 return 0;
}
#endif
