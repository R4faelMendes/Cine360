// Offline provider fixtures. No site code or signed media in this test.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned U;
static char *add(char *p,const char *s){strcpy(p,s);return p+strlen(s);}
static char *num(char *p,U v){return p+sprintf(p,"%u",v);}
static char *find5(char *p,const char *s){char *q=strstr(p,s);return q?q+strlen(s):NULL;}
static unsigned digits(const char *s){return (U)strtoul(s,NULL,10);}
static int prefix6(const char *s,const char *p){return !strncmp(s,p,strlen(p));}
static void copy5(char *p,char *s,int n,char c){while(*s&&*s!=c&&--n)*p++=*s++;*p=0;}
static int absolute6(char *out,const char *s,const char *base){
 if(!s||strlen(s)>480)return 0;
 if(prefix6(s,"//"))add(add(out,"https:"),s);
 else if(*s=='/'&&base)add(add(out,"https://netmirror.ltd"),s);
 else add(out,s);
 return 1;
}
#define CINE_APP31 1
static char response[400],*block6;
static U ss,ee,len6,firstFrame31;
#include "parse.h"
#include "language38.h"
static int row,tab;
static char title32[32];
static signed char have32[CAP33];
static int visible32(int i){return have32[i]==1;}
#include "seeds32.h"
#include "library33.h"
static int http12,lastHttp29,original35,pressed,up,tried,opened,network,rc,br;
static U keys(void){return pressed;}
static void event12(const char *s,int r){(void)s;(void)r;}
static void status5(const char *s){(void)s;}
static void trace29(const char *s,int r){(void)s;(void)r;}
static int provider6(int i){assert(!original35&&!i);tried++;return rc;}
static int hasBR35(int i){return !i&&up;}
static int handoffs41;
static char *mockCard41;
static int play_url6(char *url){
 if(vidCdn41(url)){assert(!strcmp(url,"https://prx-test.vmptp.online/sample.m3u8"));handoffs41++;return 0;}
 assert(strstr(url,".mxcontent.net/"));opened++;return 0;
}
static int load6(const char *url,int mode){
 assert(mode==2);network++;http12=200;
 if(!strcmp(url,"https://redecanaishd1.boats/serie/rauls/"))
  block6="<a href=\"https://redecanaishd1.boats/episodio/rauls-1x2/\">"
         "<a href=\"https://redecanaishd1.boats/episodio/rauls-1x1/\">"
         "<a href=\"https://redecanaishd1.boats/episodio/other-1x3/\">";
 else if(!strcmp(url,"https://redecanaishd1.boats/episodio/rauls-1x2/")||
         !strcmp(url,"https://redecanaishd1.boats/filme/vingadores-doutor-destino/"))block6=mockCard41;
 else if(!strcmp(url,"https://vidmoly.org/embed-abc123abc123.html"))
  block6="sources: [{file:\"https://prx-test.vmptp.online/sample.m3u8\"}]";
 else if(strstr(url,"playerData"))block6=br?"{\"servers_dub\":\"mixdrop=abcd1234\"}":"{\"servers_leg\":\"mixdrop=abcd1234\"}";
 else if(strstr(url,"mixdrop.st/e/"))block6="eval(function(p,a,c,k,e,d){}('1.2=\"//cdn.mxcontent.net/sample.mp4\";',10,3,'|MDCore|wurl'.split('|'),0,{}))";
 else return 18;
 len6=(U)strlen(block6);return 0;
}
#include "routes38.h"
#include "episodes38.h"
#include "auto38.h"
#include "hdroute41.h"
static void testRoutes41(char *movie){
 snapshotLoad33();list33(1,HD41);assert(entries()==3);
 mockCard41=movie;
 assert(!playHD41()&&handoffs41==1);
 pressed=0x2000;assert(!playHD41()&&handoffs41==1);pressed=0;
 mockCard41="<h1>No dubbed option</h1>";assert(playHD41()==38&&handoffs41==1);
 mockCard41=movie;row=2;
 assert(!hdSeasons41(current(),1)&&sn==1);
 hdEpisodes41();assert(en==2&&epnum[0]==1&&epnum[1]==2);
 ee=1;assert(!playHD41()&&handoffs41==2);
 epnum[1]=3;assert(playHD41()==38&&handoffs41==2);
 char page[]="<article class=\"movie\"><h2 class=\"entry-title\">Teste BR</h2>"
             "<img src=\"//image.tmdb.org/t/p/w500/example.jpg\">"
             "<a href=\"" BOAT41 "/filme/teste-br/\"></a></article>"
             "<a href=\"" BOAT41 "/filme/page/2/\">";
 int i=addTitle33(0,"987654111","Teste BR","/example.jpg",0);
 int j=addTitle33(0,"987654112","Teste BR","/example.jpg",0);
 assert(i>=0&&j>=0);have32[i]=have32[j]=1;
 assert(!moreHD41(0,page)&&cardCount41==3&&page41[0]==2);
 have32[j]=0;assert(linkListing41(page,0)==1&&cardCount41==4);
 assert(linkListing41(page,0)==1&&cardCount41==4);
 assert(!strcmp(slugFor41(i),"teste-br")&&!*slugFor41(j));
 puts("RedeCanais HD: simulated movie and episode handoff, cancellation, missing audio, ambiguity and duplicates passed");
 network=ss=ee=sn=en=0;
}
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
 char hd[]="<a href=\"#options-0\"><span class=\"server\">Vidmoly -Legendado</span></a>"
           "<a href=\"#options-11\"><span class=\"server\">Vidmoly -Dublado </span></a>"
           "<div id=\"options-0\"><iframe data-src=\"" VID41 "111111111111.html\"></iframe></div>"
           "<div id=\"options-11\"><iframe data-src=\"" VID41 "abc123abc123.html\"></iframe></div>";
 testRoutes41(hd);
 assert(videoPage41(hd,url)&&!strcmp(url,VID41 "abc123abc123.html"));
 *strstr(hd,"abc123")='@';assert(!videoPage41(hd,url)&&!*url);
 *strstr(hd,"@bc123")='a';*strstr(hd,"Dublado")='X';assert(!videoPage41(hd,url));
 assert(vidList41("sources: [{file:\"https://prx-br.vmptp.online/a/master.m3u8?t=1\"}]",url));
 assert(!vidList41("sources: [{file:\"https://prx-br.vmptp.online/a/first.ts?.m3u8\"}]",url));
 assert(!vidCdn41("https://prx-a.vmptp.online.example.org/a.m3u8"));
 assert(!vidCdn41("https://prx-a.vmptp.online/../a.ts"));
 assert(!vidCdn41("https://prx-a.vmptp.online/a.html"));
 assert(!vidCdn41("http://prx-a.vmptp.online/a.ts"));
 assert(vidCdn41("https://prx-a.vmptp.online/a.ts?t=1"));
 unsigned season,episode;
 assert(episodeLink41("rauls-1x8/\"","rauls",&season,&episode)&&season==1&&episode==8);
 assert(!episodeLink41("rauls-remake-1x8/\"","rauls",&season,&episode));
 assert(!episodeLink41("rauls-1x8/item","rauls",&season,&episode));
 assert(!episodeLink41("rauls-1x999999/\"","rauls",&season,&episode));
 char html[]="a-odisseia/\" class=link",unsafe[]="other/../../x/\"";
 assert(slug41(html,html+strlen(html),url)&&!strcmp(url,"a-odisseia"));
 assert(!slug41(unsafe,unsafe+strlen(unsafe),url));
 puts("RedeCanais HD: dubbed slot, host, manifest, slug and episode checks passed");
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
