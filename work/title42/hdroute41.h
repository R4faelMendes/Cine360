#include "boathd41.h"
static int resolveHD41(const char *page,char *url){
 char frame[512];*url=0;
 if(!prefix6(page,BOAT41 "/filme/")&&!prefix6(page,BOAT41 "/episodio/"))return 13;
 int rc=load6(page,2);event12("RedeCanais HD page",rc);
 if(rc)return rc;
 if(len6>2097152||!videoPage41((char*)block6,frame))return 38;
 if(keys()&0x2000)return 0;
 rc=load6(frame,2);event12("Vidmoly BR",rc);if(rc)return rc;
 if(len6>1048576||!vidList41((char*)block6,url))return 16;
 trace29("HD camera copy",!!(strstr((char*)block6,"HDCAM")||strstr((char*)block6,"HD-CAM")));
 return 0;
}

static int hdDetail41;
static U page41[2]={1,1};
static const char *slugFor41(U i){return slot41[i]?cards41[slot41[i]-1].slug:"";}
// Limit work to one page per explicit request. Match by type and exact
// normalized name plus year or TMDB poster. Drop ambiguous matches.
typedef struct { char title[128],art[64],slug[128]; U year,item,score,next; } Listing41;
static Listing41 listings41[50];
static U bucket41(const char *p){
 U h=0;while(*p)h=33*h+(unsigned char)*p++;
 return h&127;
}
static int linkListing41(char *p,U series){
 U buckets[128]={0},n=0;
 while(n<50&&(p=find5(p,"<article "))){
  char *end=strstr(p,"</article>");if(!end)break;
  char *q=find5(p,"class=\"entry-title\">");if(!q||q>=end)continue;
  char *t=strchr(q,'<');if(!t||t>=end||t==q||t-q>=128)continue;
  char *link=find5(p,series?"href=\"" BOAT41 "/serie/":"href=\"" BOAT41 "/filme/");
  Listing41 *l=listings41+n;
  if(!slug41(link,end,l->slug))continue;
  char name[128];copy5(name,q,sizeof name,'<');fold33(l->title,name);
  if(!*l->title)continue;
  readArt31(l->art,p,end);
  q=find5(p,"class=\"dflt-year\">");l->year=q&&q<end?digits(q):0;
  U k=bucket41(l->title);l->next=buckets[k];buckets[k]=++n;
  l->score=0;l->item=CAP33;
  p=end;
 }
 if(!n)return 0;
 for(U i=0;i<count;i++){
  if(kind[i]!=series||doc39[i]||!shown38(i))continue;
  char title[128];fold33(title,live[i]);
  for(U j=buckets[bucket41(title)];j;){
   Listing41 *l=listings41+j-1;j=l->next;
   if(strcmp(title,l->title))continue;
   U y=lookup38[i]?lookup38[i]->year:0;
   if(y&&l->year&&y!=l->year)continue;
   U score=(*l->art&&!strcmp(l->art,art30[i])?2u:0u)+(y&&y==l->year);
   if(score>l->score){l->score=score;l->item=i;}
   else if(score==l->score)l->item=CAP33;
  }
 }
 for(U j=0;j<n;j++)if(listings41[j].item<count)bind41(listings41[j].item,listings41[j].slug);
 return (int)n;
}
static U pendingPage41;
static void pageUrl41(char *url,U series,U page){
 char *p=add(url,series?BOAT41 "/serie/":BOAT41 "/filme/");
 if(page>1)add(num(add(p,"page/"),page),"/");
}
static int moreHD41(U series,char *body){
 U page=page41[series];
 int found=linkListing41(body,series);trace29("HD cards read",found);
 if(!found)return 5;
 char url[144];pageUrl41(url,series,page+1);
 page41[series]=strstr(body,url)?page+1:0;
 trace29("HD total matches",cardCount41);return 0;
}
// Only episodes explicitly linked on this series page are playable.
typedef struct {U season,episode;} Part41;
static Part41 parts41[1024];
static U partCount41,partSlot41;
static int hdSeasons41(U i,int populate){
 if(!slot41[i]||!kind[i])return 38;
 const char *slug=slugFor41(i);
 if(partSlot41!=slot41[i]||!partCount41){
  char url[230];add(add(add(url,BOAT41 "/serie/"),slug),"/");
  int rc=load6(url,2);event12("HD series",rc);if(rc)return rc;
  if(len6>2097152)return 38;
  char *p=(char*)block6;partSlot41=slot41[i];partCount41=0;
  while(partCount41<1024&&(p=find5(p,"href=\"" BOAT41 "/episodio/"))){
   Part41 *e=parts41+partCount41;
   if(episodeLink41(p,slug,&e->season,&e->episode))partCount41++;
  }
  trace29("HD episode links",partCount41);
 }
 if(populate)for(U j=0;j<partCount41;j++)addSeason38(parts41[j].season);
 return partCount41?0:38;
}
static void hdEpisodes41(void){
 for(U j=0;j<partCount41;j++)if(parts41[j].season==seasons[ss])addEpisode38(parts41[j].episode,0,NULL);
}
static int hdPage41(U i,U season,U episode,char *page){
 *page=0;
 if(!slot41[i])return 38;
 const char *slug=slugFor41(i);
 if(!kind[i]){
  if(season||episode)return 38;
  add(add(add(page,BOAT41 "/filme/"),slug),"/");return 0;
 }
 int rc=hdSeasons41(i,0);if(rc)return rc;
 for(U j=0;j<partCount41;j++)if(parts41[j].season==season&&parts41[j].episode==episode){
  char *p=add(add(add(page,BOAT41 "/episodio/"),slug),"-");
  add(num(add(num(p,season),"x"),episode),"/");return 0;
 }
 return 38;
}
static int playHD41(void){
 char page[230],url[512];lastHttp29=0;
 int r=hdPage41(current(),sn?seasons[ss]:0,sn?epnum[ee]:0,page);
 if(keys()&0x2000)return 0;
 if(!r)r=resolveHD41(page,url);
 if(keys()&0x2000||(!r&&!*url))return 0;
 if(!r)r=play_url6(url);
 if(r==18)lastHttp29=http12;
 trace29("HD route result",r);return r;
}
