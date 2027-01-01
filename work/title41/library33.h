#include "snapshot33.h"
#include "extra38.h"
#include "public39.h"
#include "public40.h"
static const Public39 *doc39[CAP33];
enum {DOCS39=9,NEW40=8};
static unsigned char fresh40[CAP33];
static const Extra38 *lookup38[CAP33];
static int mega38(U i){return !doc39[i]&&(!lookup38[i]||!lookup38[i]->name[0]);}
// Stable slots hold all metadata. The display only follows visible integer indexes.
// No scans or allocations during arrow movement. Zero denotes an empty hash slot.
static U hash33[65536],order33[CAP33],members33[2][CAP33],length33[2];
static U visibleIds33[2][CAP33],sizes33[2],unchecked33[2],cursor33[2];
static U genreSeen33[CAP33],genreEpoch33;
static int home30=1,section30,sort31=3;
static int entries(void){return (int)sizes33[tab];}
static int item30(int t,int n){
 return t>=0&&t<2&&n>=0&&(U)n<sizes33[t]?(int)visibleIds33[t][n]:-1;
}
static int current(void){int i=item30(tab,row);return i>=0?i:0;}
static int addTitle33(U type,const char *id,const char *name,const char *art,int front){
 U key=digits(id);if(!key||type>1||strlen(id)>10||!*name)return -1;
 U slot=(key*2654435761u)>>16;
 while(hash33[slot]){
  U i=hash33[slot]-1;
  if(!strcmp(id,ids[i]))return (int)i;
  slot=(slot+1)&65535u;
 }
 if(count>=CAP33)return -1;
 U i=count++;hash33[slot]=i+1;kind[i]=type;
 add(ids[i],id);copy5(live[i],(char*)name,sizeof live[i],0);copy5(art30[i],(char*)art,sizeof art30[i],0);
 if(front&&i>11){
  memmove(order33+12,order33+11,(i-11)*sizeof(U));
  order33[11]=i;
 }else order33[i]=i;
 return (int)i;
}
#include "available38.h"
#include "available40.h"
static U chosenSeason36[CAP33];
static int confirm36(U key,U season){
 U slot=(key*2654435761u)>>16;
 while(hash33[slot]){
  U i=hash33[slot]-1;
  if(digits(ids[i])==key){
   have32[i]=1;chosenSeason36[i]=season;return 1;
  }
  slot=(slot+1)&65535u;
 }
 return 0;
}
#include "hdindex41.h"
static void snapshotLoad33(void){
 if(count)return;
 for(unsigned j=0;j<sizeof start32/sizeof start32[0];j++){
  int x=addTitle33(start32[j].series,start32[j].id,start32[j].title,start32[j].art,0);
  (void)x;
 }
 const char *p=snapshot33;
 while(*p){
  U type=(U)(*p-'1');p+=2;
  char id[12],title[128],art[64];
  const char *a=strchr(p,'\t');if(!a)break;
  const char *b=strchr(a+1,'\t');if(!b)break;
  const char *c=strchr(b+1,'\n');if(!c)break;
  copy5(id,(char*)p,sizeof id,'\t');copy5(title,(char*)a+1,sizeof title,'\t');
  copy5(art,(char*)b+1,sizeof art,'\n');addTitle33(type,id,title,art,0);p=c+1;
 }
 for(unsigned j=0;j<sizeof extra38/sizeof extra38[0];j++){
  const Extra38 *x=extra38+j;
  U slot=(x->id*2654435761u)>>16;int i=-1;
  if(*x->name){
   char id[12];num(id,x->id);
   i=addTitle33(x->series,id,x->name,x->art,0);
  }else while(hash33[slot]){
   U k=hash33[slot]-1;
   if(digits(ids[k])==x->id&&kind[k]==x->series){i=(int)k;break;}
   slot=(slot+1)&65535u;
  }
  if(i>=0)lookup38[i]=x;
 }
 for(unsigned j=0;j<sizeof public39/sizeof public39[0];j++){
  const Public39 *d=public39+j;char id[12],key[24];
  num(id,3000000000u+d->id);num(key,d->id);
  int i=addTitle33(0,id,d->title,key,0);
  if(i>=0)doc39[i]=d;
 }
 for(unsigned j=0;j<sizeof tv40/sizeof tv40[0];j++){
  const Public39 *d=tv40+j;char id[12],key[24];
  num(id,3000000000u+d->id);num(key,d->id);
  int i=addTitle33(d->id>=200000000u,id,d->title,key,0);
  if(i>=0){doc39[i]=d;fresh40[i]=1;}
 }
 for(unsigned j=0;ready38[j].id;j++)confirm36(ready38[j].id,ready38[j].season);
 for(unsigned j=0;ready40[j].id;j++){
  U key=ready40[j].id,slot=(key*2654435761u)>>16;
  while(hash33[slot]){
   U i=hash33[slot]-1;
   if(digits(ids[i])==key){
    if(!have32[i]&&(!lookup38[i]||!lookup38[i]->pob))fresh40[i]=1;
    confirm36(key,ready40[j].season);break;
   }
   slot=(slot+1)&65535u;
  }
 }
 seedHD41();
}
// PT-BR folding for the controller keyboard. Ignore punctuation and accents.
static void fold33(char *dst,const char *s){
 while(*s){
  unsigned c=(unsigned char)*s++;
  if(c==195&&(*s&192)==128){
   unsigned x=((unsigned char)*s++&31);
   c=x<=5?'A':x==7?'C':x<=11?'E':x<=15?'I':x==17?'N':x<=22?'O':x<=28?'U':0;
  }else if(c>='a'&&c<='z')c-=32;
  if((c>='A'&&c<='Z')||(c>='0'&&c<='9'))*dst++=(char)c;
 }
 *dst=0;
}
// Keep verified BR sources first. Also include listings explicitly tagged as dubbed.
static int shown38(U i){return slot41[i]||doc39[i]||visible32(i)||(section30<=3&&lookup38[i]&&lookup38[i]->pob);}
static void include33(U t,U i){
 if(length33[t]>=CAP33)return;
 members33[t][length33[t]++]=i;
 if(mega38(i)&&!have32[i])unchecked33[t]++;
 if(shown38(i))visibleIds33[t][sizes33[t]++]=i;
}
static void rebuild33(int keep){
 int old=keep&&entries()?current():-1;
 for(int t=0;t<2;t++){
  U n=length33[t];sizes33[t]=unchecked33[t]=cursor33[t]=0;
  for(U j=0;j<n;j++){
   U i=members33[t][j];
   if(mega38(i)&&!have32[i])unchecked33[t]++;
   if(shown38(i)){
    if(t==tab&&(int)i==old)row=(int)sizes33[t];
    visibleIds33[t][sizes33[t]++]=i;
   }
  }
 }
 if(!entries()&&home30)tab=1-tab;
 if(row>=entries())row=0;
}
static void list33(int sec,int order){
 home30=sec==0;section30=sec;sort31=order;row=0;tab=sec==2?1:0;
 for(int t=0;t<2;t++)sizes33[t]=length33[t]=cursor33[t]=unchecked33[t]=0;
 if(sec==3){
  char needle[32];fold33(needle,title32);
  if(!*needle)return;
  for(U j=0;j<count;j++){
   U i=order33[j];char text[128];fold33(text,live[i]);
   if(!strstr(text,needle)){
    if(!lookup38[i]||!*lookup38[i]->alt)continue;
    char alt[256],limited[256];copy5(limited,(char*)lookup38[i]->alt,sizeof limited,0);
    fold33(alt,limited);if(!strstr(alt,needle))continue;
   }
   include33(0,i);
  }
 }else if(order==HD41){
  for(U j=0;j<cardCount41;j++)include33(0,cards41[j].item);
  unchecked33[0]=0;
 }else if(order==NEW40){
  for(U i=0;i<count;i++)if(fresh40[i])include33(0,i);
 }else if(order==DOCS39){
  for(U j=0;j<count;j++)if(doc39[j]&&doc39[j]->id<100000000u)include33(0,j);
  for(U j=0;j<count;j++)if(doc39[j]&&doc39[j]->id>=200000000u)include33(0,j);
  for(U j=0;j<count;j++)if(doc39[j]&&doc39[j]->id>=100000000u&&doc39[j]->id<200000000u)include33(0,j);
 }else if(order>=10){
  ++genreEpoch33;
  if(order/10==99)for(U i=0;i<count;i++)if(doc39[i]&&kind[i]==(U)tab)include33(tab,i);
 }else{
  for(int group=0;group<3;group++)for(U j=0;j<count;j++){
   U i=order33[j];
   if(group!=(visible32(i)?0:lookup38[i]?1:2))continue;
   if(!sec||kind[i]==(U)tab)include33(kind[i],i);
  }
 }
 if(!entries()&&home30)tab=1-tab;
}
static int remaining33(void){
 return (int)(unchecked33[tab]+(home30?unchecked33[1-tab]:0));
}
// Opportunistic additions are bounded per launch. A focused search or
// reaching the end of a list always takes precedence.
static U idleBudget37=60,turn37;
static int nextCheck33(void){
 if(sort31==HD41)return -1;
 // Verify enough upstream results to keep an extra screen ready. Avoid
 // issuing thousands of item/season requests just to draw one screen.
 for(int pass=0;pass<=(home30?1:0);pass++){
  int t=pass?1-tab:tab;
  if(section30!=3&&sizes33[t]>=(U)(pass?32:row+40))continue;
  while(cursor33[t]<length33[t]){
   U i=members33[t][cursor33[t]++];
   if(mega38(i)&&!have32[i])return (int)i;
  }
 }
 if(idleBudget37&&section30<=2&&sort31<10){
  int t=home30?(int)(turn37++&1):tab;
  while(cursor33[t]<length33[t]){
   U i=members33[t][cursor33[t]++];
   if(mega38(i)&&!have32[i]){idleBudget37--;return (int)i;}
  }
 }
 return -1;
}
static void addMatch33(U i,int answer){
 U t=section30==3||sort31==NEW40?0:kind[i];
 if(!have32[i]&&unchecked33[t])unchecked33[t]--;
 int was=shown38(i);
 have32[i]=(signed char)answer;
 if(was||section30>=4||answer!=1||sizes33[t]>=CAP33)return;
 visibleIds33[t][sizes33[t]++]=i;
 if(!entries()&&home30){tab=(int)t;row=0;}
}
