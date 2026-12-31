#define MAX_BR17 8
static unsigned char firstOriginal35[128];
static char providers[128][MAX_BR17][500];
static int supported6(const char *s){
 const char *p=s;while(*p&&*p!='?'&&*p!='#')p++;
 return (p-s>=4&&!memcmp(p-4,".mp4",4))||(p-s>=5&&!memcmp(p-5,".m3u8",5));
}
#include "uphost36.h"
static void providers6(char *p,char *end,unsigned index){
 if(index>=128)return;
 for(int i=0;i<MAX_BR17;i++)providers[index][i][0]=0;
 if(!end)end=p+strlen(p);
 int n=0;
 // Only the BR field is eligible. Ignore unlabelled video and original audio.
 {
  const char *key="br";int len=2;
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
     if(!dup&&source17(tmp)==6)add(providers[index][n++],tmp);
    }
    if(q<end&&*q==',')q++;
   }
   if(q>=end)break;
   cur=q;
  }
  firstOriginal35[index]=(unsigned char)n;
 }
}
static __attribute__((unused)) int hasOriginal35(unsigned ep){
 return ep<128&&firstOriginal35[ep]<MAX_BR17&&providers[ep][firstOriginal35[ep]][0];
}
static void direct5(char *page,char *end,char *out){
 (void)page;(void)end;*out=0;
}
