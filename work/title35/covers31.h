// 48 decoded cards, keyed by image path rather than the grid position.
// Keep visible covers pinned. Changing pages does not invalidate the cache.
enum {ART_SLOTS31=48};
typedef struct {
 char key[64];
 int valid;
 unsigned use;
 U image[CARD_W31*CARD_H31];
} Cover31;
static Cover31 covers31[ART_SLOTS31];
static unsigned stamp31;
static U detailArt35[ART_W35*ART_H35];
static char largeKey35[64],requested35[64];

static int coverSlot31(const char *key){
 if(!*key)return -1;
 for(int i=0;i<ART_SLOTS31;i++)if(!strcmp(covers31[i].key,key))return i;
 return -1;
}
static int visible31(const char *key){
 for(int k=0;k<2*COLUMNS35;k++){
  int q=indexCard30(k/COLUMNS35,k%COLUMNS35);
  if(q>=0&&!strcmp(art30[q],key))return 1;
 }
 return 0;
}
static void storeCover31(const char *key,int status){
 int slot=-1;
 for(int i=0;i<ART_SLOTS31;i++){
  if(!*covers31[i].key){slot=i;break;}
  if((slot<0||covers31[i].use<covers31[slot].use)&&!visible31(covers31[i].key))slot=i;
 }
 if(slot<0)return;
 Cover31 *c=covers31+slot;
 add(c->key,key);c->use=++stamp31;c->valid=!status;
 if(!status)memcpy(c->image,job31.pixels,sizeof c->image);
}
static int shown31(void){
 int n=0;
 for(int k=0;k<2*COLUMNS35;k++){
  int q=indexCard30(k/COLUMNS35,k%COLUMNS35);if(q<0)continue;
  int slot=coverSlot31(art30[q]);if(slot>=0&&covers31[slot].valid)n++;
 }
 return n;
}
