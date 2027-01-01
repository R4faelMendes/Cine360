// Host regression tests. No account, network, XEX, or playback URLs required.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static char ids[60][12];
static unsigned count;
static int __attribute__((unused)) absolute6(char *out,const char *s,const char *base){
 (void)out;(void)s;(void)base;return 0;
}
static char *add(char *d,const char *s){strcpy(d,s);return d+strlen(s);}
static char *__attribute__((unused)) copy5(char *d,char *p,int limit,char stop){
 int i=0;while(*p&&*p!=stop&&i+1<limit)d[i++]=*p++;d[i]=0;return d;
}
static char *find5(char *p,const char *s){char *q=strstr(p,s);return q?q+strlen(s):NULL;}
static unsigned digits(const char *p){return (unsigned)strtoul(p,NULL,10);}
static int prefix6(const char *s,const char *p){return !strncmp(s,p,strlen(p));}
#include "provider.h"
#include "filter32.h"
// Optionally audit stored catalog responses. No playback addresses are logged.
static void audit35(int argc,char **argv){
 static char body[196608];int films=0,episodes=0,br=0,original=0,none=0;
 for(int i=1;i<argc;i++){
  FILE *in=fopen(argv[i],"rb");if(!in)continue;
  size_t n=fread(body,1,sizeof body-1,in);fclose(in);body[n]=0;
  if(strstr(body,"select-season"))continue;
  char *p=find5(body,"class=\"card-episode\"");
  int series=p!=NULL;
  if(!series){if(!strstr(body,"data-more="))continue;p=body;films++;}
  while(p){
   char *next=series?find5(p,"class=\"card-episode\""):NULL;
   if(series)episodes++;
   providers6(p,next,0);
   if(firstOriginal35[0])br++;else if(hasOriginal35(0))original++;else none++;
   p=next;
  }
 }
 printf("Films %d episodes %d BR %d original only %d none %d\n",films,episodes,br,original,none);
}
int main(int argc,char **argv){
 if(argc>1)audit35(argc,argv);
 char url[180];assert(supported6("https://upbolt.to/test.mp4"));
 assert(source17("https://cdn.a2.upbolt.to/hls/movie.m3u8?x=a")==6);
 assert(!source17("http://upbolt.to/a")&&!source17("https://upbolt.to@evil.net/a"));
 assert(!source17("https://evilupbolt.to/a")&&!source17("https://upbolt.to/"));
 assert(!scan32("br:'https://cdn.invalid/a.mp4,https://cdn.invalid/b.m3u8'",0));
 assert(type32(283)==1&&type32(107653)==20&&type32(-3)==0);
 add(submitted32,"HOMEM ARANHA 3");searchURL32(url);
 assert(!strcmp(url,"/desktop/1.2.2/?page=searchItem&title=homem%20aranha%203"));
 assert(scan32("br: 'https://lulula.site/1, https://upbolt.to/2'",0));
 assert(!scan32("br: 'https://lulula.site/1', en: 'https://upbolt.to/2'",0));
 assert(!scan32("br: 'https://upbolt.to.example.com/3'",0));
 assert(!scan32("br: '', en:'https://upbolt.to/1'",0));
 assert(!scan32("br: 'https://upbolt.to/1'",1));
 assert(scan32("class=\"card-episode\" br:'https://lulula.site/1' class=\"card-episode\" \"br\":\"https://upbolt.to/2\"",1));
 assert(!scan32("class=\"card-episode\" br:'https://lulula.site/1' class=\"card-episode\" en:'https://upbolt.to/2'",1));
 providers6("eng:'https://upbolt.to/x,https://lulust.com/b',br:''",NULL,0);
 assert(!up32(0)&&!hasOriginal35(0)&&!providers[0][0][0]);
 char both[]="eng:'https://upbolt.to/abc',br:'https://playerwish.com/123',br:'https://upbolt.to/abc' END eng:'https://upbolt.to/zzz'";
 providers6(both,strstr(both," END"),0);
 assert(firstOriginal35[0]==1&&!hasOriginal35(0)&&up32(0)&&source17(providers[0][0])==6);
 count=1;add(ids[0],start32[0].id);
 assert(lookup32(ids[0])==1&&checks32()==1);
 remember32(0,-1);assert(lookup32(ids[0])==-1&&!visible32(0)&&!checks32());
 assert(!visible32(0));
 remember32(0,1);assert(lookup32(ids[0])==1&&visible32(0));
 add(ids[0],"123");remember32(0,-2);assert(!lookup32(ids[0]));
 direct5("",NULL,url);assert(!url[0]);
 puts("OK: checks of genres, search encoding, BR, episodes, exact host, stale and temporary results");
 return 0;
}
