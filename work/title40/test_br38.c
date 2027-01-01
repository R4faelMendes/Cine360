// Offline provider fixtures. No site code or signed media in this test.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned U;
typedef struct {unsigned id,pob,series,year;const char *slug,*net,*name,*art,*alt;} Extra38;
static char *add(char *p,const char *s){strcpy(p,s);return p+strlen(s);}
static char *num(char *p,U v){return p+sprintf(p,"%u",v);}
static char *find5(char *p,const char *s){char *q=strstr(p,s);return q?q+strlen(s):NULL;}
static unsigned digits(char *s){return (U)strtoul(s,NULL,10);}
static int prefix6(const char *s,const char *p){return !strncmp(s,p,strlen(p));}
static void copy5(char *p,char *s,int n,char c){while(*s&&*s!=c&&--n)*p++=*s++;*p=0;}
static int absolute6(char *out,const char *s,const char *base){
 if(!s||strlen(s)>480)return 0;
 if(prefix6(s,"//"))add(add(out,"https:"),s);
 else if(*s=='/'&&base)add(add(out,"https://netmirror.ltd"),s);
 else add(out,s);
 return 1;
}
#include "provider.h"
#include "language38.h"
static char response[400],urls[128][512],episodes[128][84],*block6;
static U seasons[32],epnum[128],en,sn,ss,ee,len6,firstFrame31;
static int http12,lastHttp29,original35,pressed,up,tried,opened,network,rc,br;
static U keys(void){return pressed;}
static void event12(const char *s,int r){(void)s;(void)r;}
static void status5(const char *s){(void)s;}
static void trace29(const char *s,int r){(void)s;(void)r;}
static int provider6(int i){assert(!original35&&!i);tried++;return rc;}
static int hasBR35(int i){return !i&&up;}
static int play_url6(char *url){assert(strstr(url,".mxcontent.net/"));opened++;return 0;}
static int load6(const char *url,int mode){
 assert(mode==2);network++;http12=200;
 if(strstr(url,"playerData"))block6=br?"{\"servers_dub\":\"mixdrop=abcd1234\"}":"{\"servers_leg\":\"mixdrop=abcd1234\"}";
 else if(strstr(url,"mixdrop.st/e/"))block6="eval(function(p,a,c,k,e,d){}('1.2=\"//cdn.mxcontent.net/sample.mp4\";',10,3,'|MDCore|wurl'.split('|'),0,{}))";
 else return 18;
 len6=(U)strlen(block6);return 0;
}
#include "routes38.h"
#include "episodes38.h"
#include "auto38.h"
static void testLanguage(void){
 assert(language38((unsigned char*)"por")==1&&language38((unsigned char*)"eng")==-1);
 assert(track38(0,1)&&!track38(0,2)&&!track38(-1,1)&&track38(1,2));
 assert(!hlsLanguage38("#EXT-X-MEDIA:TYPE=AUDIO,LANGUAGE=\"en\"\n"));
 assert(hlsLanguage38("#EXT-X-MEDIA:TYPE=SUBTITLES,LANGUAGE=\"en\"\n#EXT-X-MEDIA:TYPE=AUDIO,LANGUAGE=\"pt-BR\"\n"));
 unsigned char pat[188]={71,64,10,16,0,2,176,35,0,1,193,0,0,225,0,240,0,
  15,225,1,240,6,10,4,'e','n','g',0,15,225,2,240,6,10,4,'p','o','r',0};
 assert(audioPid38(pat,sizeof pat)==258);
 pat[35]='e';assert(audioPid38(pat,sizeof pat)==-2);
 pat[7]=24;assert(audioPid38(pat,sizeof pat)==-2);
 pat[7]=18;pat[21]=0;assert(audioPid38(pat,sizeof pat)==257);
 assert(audioPid38(pat,187)==-1);
}
int main(void){
 char url[512],code[50];
 assert(minas39("https://mediaserver.almg.gov.br/acervo/299/385/1299385.mp4"));
 assert(!minas39("https://mediaserver.almg.gov.br/acervo/299/385/1299385.mp4.mp4"));
 assert(camMedia39("https://imagem.camara.leg.br/internet/midias/Tv/2007/docs.mp4"));
 assert(!camMedia39("https://imagem.camara.leg.br.example.org/internet/midias/Tv/2007/docs.mp4"));
 assert(!mixMedia38("https://fakemxcontent.net/v.mp4")&&!mixMedia38("https://cdn.mxcontent.net/v.m3u8"));
 assert(!mixCode38("{\"servers_dub\":\"mixdrop=hide\",\"servers_leg\":\"mixdrop=AAbb123\"}",code));
 assert(mixCode38("{\"servers_dub\":\"byse=hide&amp;mixdrop=AAbb123\"}",code)&&!strcmp(code,"AAbb123"));
 assert(!mixCode38("{\"servers_dub\":\"mixdrop=aaaaaaa/../../z\"}",code));
 assert(netFile38("{\"mode\":\"hls\",\"captions\":\"pt-BR\",\"m3u8\":\"/hls/stream.m3u8\"}",url)==38);
 assert(netFile38("{\"mode\":\"hls\",\"audioLanguage\":\"en\",\"m3u8\":\"/hls/stream.m3u8\"}",url)==38);
 assert(netFile38("{\"mode\":\"hls\",\"audioLanguage\":\"pt-BR\",\"m3u8\":\"/hls/stream.m3u8\"}",url)==0);
 assert(netFile38("{\"mode\":\"hls\",\"audioLanguage\":\"pt-BR\",\"m3u8\":\"https://else.invalid/x.m3u8\"}",url)==13);
 Extra38 x={8,9,0,2020,"","","","",""};active38=&x;up=br=1;
 assert(!automatic38()&&tried==1&&network==0);
 rc=16;assert(!automatic38()&&tried==2&&network==2&&opened==1);
 firstFrame31=1;assert(automatic38()==16&&network==2);
 firstFrame31=0;pressed=0x2000;assert(!automatic38()&&network==2);
 pressed=up=0;br=0;assert(automatic38()==16&&opened==1);
 br=1;assert(!automatic38()&&opened==2);
 sn=1;en=1;epnum[0]=2;add(providers[0][0],"second");
 assert(parseP38("{\"episodes\":[{\"number\":\"1\",\"title\":\"A\\u00e7\\u00e3o\",\"url\":\"" POB38 "/episodios/online/t-1x1-dublado-991/\"},{\"number\":\"2\",\"title\":\"B\",\"url\":\"" POB38 "/episodios/online/t-1x2-dublado-992/\"}]}"));
 assert(en==2&&pob38(0)==991&&pob38(1)==992&&epnum[1]==2&&!strcmp(providers[1][0],"second")&&!strcmp(episodes[0],"Ação"));
 assert(!parseP38("{\"episodes\":[{\"number\":\"3\",\"url\":\"" POB38 "/episodios/online/t-1x3-legendado-993/\"}]}"));
 testLanguage();puts("OK: BR only, fallback, cancel, first frame, MP4, PMT, HLS, seasons and host checks");
}
