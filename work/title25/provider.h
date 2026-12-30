#define MAX_BR17 12
static char providers[128][MAX_BR17][500];
static int supported6(const char *s){
 const char *p=s;while(*p&&*p!='?'&&*p!='#')p++;
 return (p-s>=4&&!memcmp(p-4,".mp4",4))||(p-s>=5&&!memcmp(p-5,".m3u8",5));
}
static int source17(const char *s){
 const char *names[]={"https://vidhigh-play.com/","https://vidhigh-player.com/","https://lulula.site/","https://vidara.so/","https://playmate.to/","https://megafl.upns.live/","https://upbolt.to/","https://filemoon.sx/","https://vidhigh-stream.com/","https://vidhigh-embed.com/","https://jodwish.com/","https://vidnest.live/","https://vidnest.io/"};
 for(unsigned i=0;i<sizeof names/sizeof names[0];i++)if(prefix6(s,names[i]))return (i<2||i==8||i==9)?1:i==10?8:i>=11?9:(int)i;
 return 0;
}
static void providers6(char *p,char *end,unsigned index){
 if(index>=128)return;
 for(int i=0;i<MAX_BR17;i++)providers[index][i][0]=0;
 if(!end)end=p+strlen(p);
 char *br=p;
 for(;end-br>=3;br++){
 if(br[0]!='b'||br[1]!='r'||(br!=p&&((br[-1]>='a'&&br[-1]<='z')||br[-1]=='_')))continue;
 char *q=br+2;
 if(q<end&&(*q==34||*q==39))q++;
 while(q<end&&*q<=32)q++;
 if(q==end||*q++!=':')continue;
 while(q<end&&*q<=32)q++;
 if(q==end||(*q!=34&&*q!=39))continue;
 char quote=*q++;int n=0;
 while(q<end&&*q!=quote&&n<MAX_BR17){
 char *a=q;while(q<end&&*q!=quote&&*q!=',')q++;
 char *b=q;while(a<b&&*a<=32)a++;while(b>a&&b[-1]<=32)b--;
 if(b-a>8&&b-a<500&&!memcmp(a,"https://",8)){
 int dup=0;for(int j=0;j<n;j++)if(strlen(providers[index][j])==(size_t)(b-a)&&!memcmp(providers[index][j],a,b-a))dup=1;
 if(!dup){memcpy(providers[index][n],a,b-a);providers[index][n++][b-a]=0;}
 }
 if(q<end&&*q==',')q++;
 }
 return;
 }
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



