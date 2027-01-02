// Session-only HD associations use the same IDs as history and watch later.
// Only slugs are retained. Never persist a player URL or a signed manifest.
enum { HD41=7, MAX_HD41=1024 };
typedef struct { U item; char slug[128]; } HdItem41;
static HdItem41 cards41[MAX_HD41];
static unsigned short slot41[CAP33];
static U cardCount41;
static void bind41(U i,const char *slug){
 if(i>=count||slot41[i]||cardCount41==MAX_HD41||!*slug||strlen(slug)>=sizeof cards41[0].slug)return;
 HdItem41 *c=cards41+cardCount41;
 c->item=i;copy5(c->slug,(char*)slug,sizeof c->slug,0);
 slot41[i]=(unsigned short)++cardCount41;
}
static void seed41(U id,U series,const char *slug){
 U slot=(id*2654435761u)>>16;
 while(hash33[slot]){
  U i=hash33[slot]-1;
  if(digits(ids[i])==id&&kind[i]==series){bind41(i,slug);return;}
  slot=(slot+1)&65535u;
 }
}
static void seedHD41(void){
 seed41(66630157,0,"vingadores-doutor-destino");
 seed41(1000073812,0,"a-odisseia");
 seed41(66630038,1,"rauls");
}
