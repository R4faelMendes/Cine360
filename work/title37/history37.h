// Recent plays, newest first. Keep one record for each film or episode.
// Independent of catalog ordering, signed addresses, and console identifiers.
enum {MAX_WATCH37=2048, MAGIC37=0x43333748u};
typedef struct {U id,season,episode,at,total;} Play37;
typedef struct {U magic,seq,count,check;Play37 items[MAX_WATCH37];} History37;
static History37 history37,staging37;
static int historyStore37;
static int historyIO37(int write,U page,History37 *data);
static U historyCheck37(const History37 *h){
 U sum=h->seq^h->count^MAGIC37;
 const unsigned char *p=(const unsigned char*)h->items;
 for(U i=0;i<h->count*sizeof(Play37);i++)sum=(sum^p[i])*16777619u;
 return sum;
}
static int validHistory37(const History37 *h){
 if(h->magic!=MAGIC37||h->count>MAX_WATCH37||h->check!=historyCheck37(h))return 0;
 for(U i=0;i<h->count;i++){
  const Play37 *p=h->items+i;
  if(!p->id||p->total>90000000||p->at>p->total)return 0;
 }
 return 1;
}
static void loadHistory37(void){
 memset(&history37,0,sizeof history37);history37.seq=1;
 for(U page=0;page<2;page++){
  if(!historyIO37(0,page,&staging37)||!validHistory37(&staging37)||(staging37.seq&1)!=page)continue;
  if(!history37.magic||(int32_t)(staging37.seq-history37.seq)>0)history37=staging37;
 }
}
static int saveHistory37(void){
 history37.magic=MAGIC37;history37.seq++;
 history37.check=historyCheck37(&history37);
 if(historyIO37(1,history37.seq&1,&history37))return 1;
 history37.seq--;return 0;
}
static const Play37 *played37(U id,U season,U episode,int any){
 for(U i=0;i<history37.count;i++){
  const Play37 *p=history37.items+i;
  if(p->id==id&&(any||(p->season==season&&p->episode==episode)))return p;
 }
 return NULL;
}
static int completed37(const Play37 *p){
 return p&&p->total&&p->at>=p->total-p->total/20;
}
static U resumePoint37(const Play37 *p){
 return p&&p->at>=5000&&!completed37(p)?p->at:0;
}
static int record37(U id,U season,U episode,U at,U duration){
 if(!id||duration>90000000)return 0;
 const Play37 *old=played37(id,season,episode,0);
 U shift=old?(U)(old-history37.items):history37.count;
 if(!old&&history37.count<MAX_WATCH37)history37.count++;
 if(shift==MAX_WATCH37)shift--;
 memmove(history37.items+1,history37.items,shift*sizeof(Play37));
 history37.items[0]=(Play37){id,season,episode,at>duration?duration:at,duration};
 return saveHistory37();
}
