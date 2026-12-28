static char live[60][88],ids[60][12],summary[480],episodes[128][84],urls[128][512];
static unsigned count,kind[60],seasons[32],sn,epnum[128],en;
static int parse_titles(void){
 count=0;char *p=response;
 while(count<60&&(p=find5(p,"class=\"layout-title\">"))){
 while(*p&&*p<=32)p++;
 unsigned type=*p=='F'?0:*p=='S'?1:2;
 char *next=find5(p,"class=\"layout-title\">"),*q=p;
 while(count<60&&(q=find5(q,"onclick=\"openItem("))&&(!next||q<next)){
 char *title=find5(q,"<h3 class=\"title\">");if(!title||!digits(q))continue;
 num(ids[count],digits(q));copy5(live[count],title,88,'<');kind[count++]=type;q=title;
 }
 }
 return count?0:5;
}
static void direct5(char *page,char *end,char *out){
 *out=0;
 char *p=find5(page,"<video");if(!p||(end&&p>=end))return;
 char *close=find5(p,"</video>");char *src=find5(p,"src=\"");
 if(!src||!close||src>=close||(end&&src>=end))return;
 const char pref[]="https://" SERVER "/";
 if(strlen(src)>=sizeof pref-1&&!memcmp(src,pref,sizeof pref-1))src+=sizeof pref-2;
 if(src[0]!='/'||src[1]=='/')return;
 int i=0;for(;src[i]&&src[i]!='"'&&i<510;i++)if(src[i]<33||src[i]>126)return;
 if(src[i]!='"')return;
 memcpy(out,src,i);out[i]=0;if(!find5(out,".mp4"))*out=0;
}
static void details5(void){
 sn=en=0;summary[0]=urls[0][0]=0;
 char *p=find5(response,"data-more=\"\"");if(p)p=find5(p,">");
 if(p){while(*p&&*p<=32)p++;copy5(summary,p,sizeof summary,'<');}
 p=response;while(sn<32&&(p=find5(p,"select-season\" data-season=\"")))seasons[sn++]=digits(p);
 if(!sn)direct5(response,NULL,urls[0]);
}
static void parse_episodes(void){
 char *p=response;en=0;urls[0][0]=0;
 while(en<128&&(p=find5(p,"class=\"card-episode\""))){
 char *next=find5(p,"class=\"card-episode\""),*name=find5(p,"<span class=\"name\">"),*n=find5(p,"episode_num:\"");
 if(!name||!n||(next&&(name>=next||n>=next)))continue;
 epnum[en]=digits(n);copy5(episodes[en],name,84,'<');direct5(p,next,urls[en]);en++;
 }
}

