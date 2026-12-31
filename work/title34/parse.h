#ifdef CINE_APP31
#define CAP33 32768
#else
#define CAP33 60
#endif
static char live[CAP33][128],ids[CAP33][12],summary[480],episodes[128][84],urls[128][512];
static unsigned count,kind[CAP33],seasons[32],sn,epnum[128],en;
static char art30[CAP33][64];
static void readArt31(char *art,char *q,char *end){
 art[0]=0;
 char *p=find5(q,"image.tmdb.org/t/p/");
 if(!p||p>=end)return;
 p=strchr(p,'/');if(!p||p>=end)return;
 char *ext=strstr(p,".jpg");if(!ext||ext>=end||ext-p>50)return;
 for(char *k=p+1;k<ext;k++)if(!((*k>='0'&&*k<='9')||(*k>='a'&&*k<='z')||(*k>='A'&&*k<='Z')||*k=='-'||*k=='_'))return;
 memcpy(art,p,ext+4-p);art[ext+4-p]=0;
}
static __attribute__((unused)) int parse_titles(void){
 count=0;char *p=response;
 while(count<60&&(p=find5(p,"class=\"layout-title\">"))){
 while(*p&&*p<=32)p++;
 unsigned type=*p=='F'?0:*p=='S'?1:2;
 char *next=find5(p,"class=\"layout-title\">"),*q=p;
 while(count<60&&(q=find5(q,"onclick=\"openItem("))&&(!next||q<next)){
 char *title=find5(q,"<h3 class=\"title\">");if(!title||!digits(q))continue;
 readArt31(art30[count],q,title);num(ids[count],digits(q));copy5(live[count],title,88,'<');kind[count++]=type;q=title;
 }
 }
 return count?0:5;
}
#include "provider.h"
static void details5(void){
 sn=en=0;summary[0]=urls[0][0]=0;
 char *p=find5(response,"data-more=\"\"");if(p)p=find5(p,">");
 if(p){while(*p&&*p<=32)p++;copy5(summary,p,sizeof summary,'<');}
 p=response;while(sn<32&&(p=find5(p,"select-season\" data-season=\"")))seasons[sn++]=digits(p);
 providers6(response,NULL,0);if(!sn)direct5(response,NULL,urls[0]);
}
static void parse_episodes(void){
 char *p=response;en=0;urls[0][0]=0;
 while(en<128&&(p=find5(p,"class=\"card-episode\""))){
 char *next=find5(p,"class=\"card-episode\""),*name=find5(p,"<span class=\"name\">"),*n=find5(p,"episode_num:\"");
 if(!name||!n||(next&&(name>=next||n>=next)))continue;
 epnum[en]=digits(n);copy5(episodes[en],name,84,'<');providers6(p,next,en);direct5(p,next,urls[en]);en++;
 }
}
