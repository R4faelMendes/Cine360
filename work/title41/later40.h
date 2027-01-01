// One list per console. Store only stable catalog IDs, newest first.
// Two alternating pages survive incomplete writes, like the play history.
enum {LATER40=5,LIMIT40=2048,MAGIC40=0x4334304cu};
typedef struct {U magic,seq,count,check,id[LIMIT40];} Later40;
static Later40 later40,page40;
static int laterStore40;
static int laterIO40(int write,U page,Later40 *data);
static U checkLater40(const Later40 *d){
 U h=MAGIC40^d->seq^d->count;
 for(U i=0;i<d->count;i++)h=(h^d->id[i])*16777619u;
 return h;
}
static void loadLater40(void){
 memset(&later40,0,sizeof later40);
 for(U i=0;i<2;i++){
  if(!laterIO40(0,i,&page40)||page40.magic!=MAGIC40||page40.count>LIMIT40||
     (page40.seq&1)!=i||checkLater40(&page40)!=page40.check)continue;
  if(!later40.magic||(int32_t)(page40.seq-later40.seq)>0)later40=page40;
 }
}
static int inLater40(U key){
 for(U j=0;j<later40.count;j++)if(later40.id[j]==key)return (int)j;
 return -1;
}
static int toggleLater40(U key){
 if(!key)return -1;
 int k=inLater40(key);
 if(k>=0){
  --later40.count;
  memmove(later40.id+k,later40.id+k+1,(later40.count-(U)k)*sizeof(U));
  later40.id[later40.count]=0;
 }else{
  if(later40.count==LIMIT40)return -1;
  memmove(later40.id+1,later40.id,later40.count*sizeof(U));
  later40.id[0]=key;later40.count++;
 }
 later40.magic=MAGIC40;later40.seq++;later40.check=checkLater40(&later40);
 if(laterIO40(1,later40.seq&1,&later40))return 1;
 later40.seq--;return 0;
}
