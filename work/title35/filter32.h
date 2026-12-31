#include "seeds32.h"
static const struct {int id;const char *name;} genres32[]={
 {0,"Todos"},{28,"Ação"},{16,"Animação"},{12,"Aventura"},
 {35,"Comédia"},{80,"Crime"},{99,"Documentário"},{10776,"Dorama"},
 {18,"Drama"},{10788,"Dramas curtos"},{10751,"Família"},{14,"Fantasia"},
 {37,"Faroeste"},{878,"Ficção"},{10752,"Guerra"},{36,"História"},
 {10787,"LGBT"},{9648,"Mistério"},{52,"Policial"},{10749,"Romance"},
 {10765,"Sci-Fi"},{27,"Terror"},{53,"Suspense"},{49,"Vida escolar"}
};
static int only32=0,panel32,key32,section32;
static char query32[32],submitted32[32],title32[32];
static const char keys32[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

static int type32(int order){
 for(int i=0;i<24;i++)if(genres32[i].id==order/10)return i;
 return 0;
}
static int up32(unsigned ep){
 if(ep>=128)return 0;
 for(int i=0;i<firstOriginal35[ep]&&providers[ep][i][0];i++)if(source17(providers[ep][i])==6)return 1;
 return 0;
}
// One listing at a time. Only cache confirmed answers in this session.
// Recheck every episode on opening the season. Never synthesize playback links.
#ifndef CAP33
#define CAP33 60
#endif
static signed char have32[CAP33];
static struct {unsigned id;int found;} seen32[512];
static unsigned ring32;
static __attribute__((unused)) int lookup32(const char *id){
 unsigned n=digits(id);
 if(!n)return 0;
 for(int i=0;i<512;i++)if(seen32[i].id==n)return seen32[i].found;
 for(unsigned i=0;i<sizeof start32/sizeof start32[0];i++)if(!strcmp(id,start32[i].id))return 1;
 return 0;
}
static void remember32(unsigned i,int found){
 if(i>=count)return;
 have32[i]=found;
 if(found==-2)return;
 unsigned n=digits(ids[i]);
 for(int j=0;j<512;j++)if(seen32[j].id==n){seen32[j].found=found;return;}
 unsigned j=ring32++%512;
 seen32[j].id=n;seen32[j].found=found;
}
static int visible32(int i){return !only32||have32[i]==1;}
static __attribute__((unused)) int checks32(void){
 int n=0;for(unsigned i=0;i<count;i++)if(!have32[i])n++;
 return n;
}
static int scan32(char *p,int series){
 // Scratch provider slots are used exclusively while the menu is active.
 if(!series){providers6(p,NULL,127);return up32(127);}
 while((p=find5(p,"class=\"card-episode\""))){
  char *end=find5(p,"class=\"card-episode\"");
  providers6(p,end,127);if(up32(127))return 1;
 }
 return 0;
}
static __attribute__((unused)) void searchURL32(char *out){
 char *p=add(out,"/desktop/1.2.2/?page=searchItem&title=");
 for(const char *c=submitted32;*c;c++){
  if(*c==' ')p=add(p,"%20");
  else *p++=(*c>='A'&&*c<='Z')?*c+32:*c;
 }
 *p=0;
}
