#define MAX_BR17 24
static unsigned char firstOriginal35[128];
static char providers[128][MAX_BR17][500];
static int supported6(const char *s){
 const char *p=s;while(*p&&*p!='?'&&*p!='#')p++;
 return (p-s>=4&&!memcmp(p-4,".mp4",4))||(p-s>=5&&!memcmp(p-5,".m3u8",5));
}
static int source17(const char *s){
 if(prefix6(s,"https://lulustream.com/")||prefix6(s,"https://lulust.com/"))return 2;
 if(prefix6(s,"https://playerwish.com/"))return 8;
 if(prefix6(s,"https://mega.upns.pro/")||prefix6(s,"https://playoba.upns.pro/"))return 5;
 if(prefix6(s,"https://listeamed.net/")||prefix6(s,"https://embedorigin.cc/")||
    prefix6(s,"https://streamasia.live/")||prefix6(s,"https://megafrixapi.com/hide/")||
    prefix6(s,"https://vids.st/")||prefix6(s,"https://playstream.strp2p.live/")||
    prefix6(s,"https://obaflix.player4me.vip/"))return 10;
 const char *names[]={"https://vidhigh-play.com/","https://vidhigh-player.com/","https://lulula.site/","https://vidara.so/","https://playmate.to/","https://megafl.upns.live/","https://upbolt.to/","https://filemoon.sx/","https://vidhigh-stream.com/","https://vidhigh-embed.com/","https://jodwish.com/","https://vidnest.live/","https://vidnest.io/"};
 for(unsigned i=0;i<sizeof names/sizeof names[0];i++)if(prefix6(s,names[i]))return (i<2||i==8||i==9)?1:i==10?8:i>=11?9:(int)i;
 return 0;
}
static void providers6(char *p,char *end,unsigned index){
 if(index>=128)return;
 for(int i=0;i<MAX_BR17;i++)providers[index][i][0]=0;
 if(!end)end=p+strlen(p);
 int n=0;
 // Each pass is bounded by the next episode. Keep BR links first, including
 // when the original-language field precedes them in the server response.
 for(int lang=0;lang<2;lang++){
  const char *key=lang?"eng":"br";int len=lang?3:2;
  for(char *cur=p;end-cur>=len&&n<MAX_BR17;cur++){
   if(memcmp(cur,key,len)||(cur!=p&&((cur[-1]>='a'&&cur[-1]<='z')||cur[-1]=='_')))continue;
   char *q=cur+len;
   if(q<end&&(*q==34||*q==39))q++;
   while(q<end&&*q<=32)q++;
   if(q==end||*q++!=':')continue;
   while(q<end&&*q<=32)q++;
   if(q==end||(*q!=34&&*q!=39))continue;
   char quote=*q++;
   while(q<end&&*q!=quote&&n<MAX_BR17){
    char *a=q;while(q<end&&*q!=quote&&*q!=',')q++;
    char *b=q;while(a<b&&*a<=32)a++;while(b>a&&b[-1]<=32)b--;
    if(b-a>8&&b-a<500&&!memcmp(a,"https://",8)){
     char tmp[500];memcpy(tmp,a,b-a);tmp[b-a]=0;
     int dup=0;for(int j=0;j<n;j++)if(!strcmp(providers[index][j],tmp))dup=1;
     if(!dup&&(supported6(tmp)||source17(tmp)))add(providers[index][n++],tmp);
    }
    if(q<end&&*q==',')q++;
   }
   if(q>=end)break;
   cur=q;
  }
  if(!lang)firstOriginal35[index]=(unsigned char)n;
 }
}
static __attribute__((unused)) int hasOriginal35(unsigned ep){
 return ep<128&&firstOriginal35[ep]<MAX_BR17&&providers[ep][firstOriginal35[ep]][0];
}
static void direct5(char *page,char *end,char *out){
 *out=0;
 char *p=find5(page,"<video");if(!p||(end&&p>=end))return;
 char *close=find5(p,"</video>");if(!close||(end&&close>end))return;
 while((p=find5(p,"src="))&&p<close){
 char quote=*p;if(quote!='\"'&&quote!='\'')continue;
 char tmp[512];copy5(tmp,++p,sizeof tmp,quote);
 if(!supported6(tmp))continue;
 char base[820];add(add(add(base,"https://"),host6),path);
 if(absolute6(out,tmp,base))return;
 }}
