// Merge seasons and episodes by number, never by the display row.
static const Extra38 *active38;
static unsigned epP38[128];
static int megaSeries38;
static unsigned addSeason38(unsigned season){
 if(!season||season>9999)return 32;
 for(unsigned i=0;i<sn;i++)if(seasons[i]==season)return i;
 if(sn==32)return 32;
 seasons[sn]=season;return sn++;
}
static void addEpisode38(unsigned number,unsigned id,const char *name){
 if(!number||number>99999)return;
 for(unsigned i=0;i<en;i++)if(epnum[i]==number){
  if(id&&!epP38[i])epP38[i]=id;
  return;
 }
 if(en>=128)return;
 unsigned i=0;while(i<en&&epnum[i]<number)i++;
 if(i<en){
#define SHIFT38(field) memmove(field+i+1,field+i,(en-i)*sizeof field[0])
  SHIFT38(epnum);SHIFT38(epP38);SHIFT38(episodes);SHIFT38(providers);
  SHIFT38(firstOriginal35);SHIFT38(urls);
#undef SHIFT38
 }
 en++;urls[i][0]=0;memset(providers[i],0,sizeof providers[i]);
 firstOriginal35[i]=0;epnum[i]=number;epP38[i]=id;
 if(name&&*name)copy5(episodes[i],(char*)name,84,0);
 else num(add(episodes[i],"Episódio "),number);
}
static void seasons38(void){
 char url[380];char *p;
 if(*active38->slug&&strlen(active38->slug)<250){
  add(add(url,POB38),active38->slug);
  int r=load6(url,2);event12("PobreFlix seasons",r);
  if(!r&&len6<=2097152){
   p=(char*)block6;
   while((p=find5(p,"data-season=\""))){
    char *q=strchr(p,'"');
    if(q&&prefix6(q,"\" data-for-audio=\"Dublado\""))addSeason38(digits(p));
   }
  }
 }
}
static int parseP38(char *json){
 unsigned found=0;char url[420],name[224];char *p=find5(json,"\"episodes\":[");
 if(!p)return 0;
 while((p=find5(p,"\"number\":\""))){
  unsigned n=digits(p);char *next=strstr(p,"\"number\":\""),*q;
  if(!n||n>99999)continue;
  q=field38(p,"\"url\":\"",url,sizeof url);
  if(!q||(next&&q>=next)||!prefix6(url,POB38 "/episodios/online/"))continue;
  char *last=NULL;for(char *s=url;*s;s++)if(*s=='-')last=s+1;
  if(!last||!digits(last)||strstr(url,"-legendado-"))continue;
  char *end=last;while(*end>='0'&&*end<='9')end++;
  if(strcmp(end,"/"))continue;
  q=field38(p,"\"title\":\"",name,sizeof name);
  addEpisode38(n,digits(last),q&&(!next||q<next)?name:NULL);found++;
 }
 return found!=0;
}
static int seasonP38(unsigned id,unsigned season){
 char url[280];char *p=num(add(url,BOX38 "episodesList&id="),id);
 add(num(add(p,"&season="),season),"&audio=Dublado");
 int r=load6(url,2);event12("PobreFlix episodes",r);
 return !r&&len6<=2097152&&parseP38((char*)block6);
}
static void extraEpisodes38(void){
 if(!active38)return;
 if(active38->pob)seasonP38(active38->pob,seasons[ss]);

}
static unsigned pob38(unsigned i){
 return !active38||i>=128?0:sn?epP38[i]:active38->pob;
}
static int mirror38(unsigned i){
 return active38&&*active38->net&&(!sn||i<en);
}
