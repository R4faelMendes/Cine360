// Host regression tests. No account, network, XEX, or playback URLs required.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static char ids[60][12],host6[160],path[640];
static unsigned count;
static int absolute6(char *out,const char *s,const char *base){
 (void)out;(void)s;(void)base;return 0;
}
static char *add(char *d,const char *s){strcpy(d,s);return d+strlen(s);}
static char *copy5(char *d,char *p,int limit,char stop){
 int i=0;while(*p&&*p!=stop&&i+1<limit)d[i++]=*p++;d[i]=0;return d;
}
static char *find5(char *p,const char *s){char *q=strstr(p,s);return q?q+strlen(s):NULL;}
static unsigned digits(const char *p){return (unsigned)strtoul(p,NULL,10);}
static int prefix6(const char *s,const char *p){return !strncmp(s,p,strlen(p));}
#include "provider.h"
#include "filter32.h"
int main(void){
 char url[180];only32=1;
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
 count=1;add(ids[0],start32[0].id);
 assert(lookup32(ids[0])==1&&checks32()==1);
 remember32(0,-1);assert(lookup32(ids[0])==-1&&!visible32(0)&&!checks32());
 only32=0;assert(visible32(0));only32=1;
 remember32(0,1);assert(lookup32(ids[0])==1&&visible32(0));
 add(ids[0],"123");remember32(0,-2);assert(!lookup32(ids[0]));
 direct5("",NULL,url);assert(!url[0]);
 puts("OK: checks of genres, search encoding, BR, episodes, exact host, stale and temporary results");
 return 0;
}
