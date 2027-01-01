// Keep compressed TS bytes only during a single rendition. The demuxer
// rewrites block6 in place, so never point it at a retained copy.
enum {RECENT35=6,MAX_BYTES35=24*1024*1024};
typedef struct {unsigned char *data;unsigned size,age;int index;} Segment35;
static Segment35 recent35[RECENT35];
static unsigned bytes35,age35;
static void evict35(Segment35 *p){
 if(p->data){bytes35-=p->size;free(p->data);}
 *p=(Segment35){0};
}
static void clearRecent35(void){
 for(int i=0;i<RECENT35;i++)evict35(recent35+i);
 age35=0;
}
static Segment35 *lookupSegment35(int index){
 for(int i=0;i<RECENT35;i++)if(recent35[i].data&&recent35[i].index==index)return recent35+i;
 return NULL;
}
static int restore35(int index){
 Segment35 *p=lookupSegment35(index);
 if(!p)return 0;
 len6=p->size;memcpy(block6,p->data,len6);memset(block6+len6,0,64);
 p->age=++age35;return 1;
}
static void retainData36(int index,const unsigned char *src,unsigned size){
 if(!size||size>sizeof backing31-64||size%188||src[0]!=71||lookupSegment35(index))return;
 Segment35 *p=NULL;
 do{
  p=recent35;
  for(int i=1;i<RECENT35;i++){
   Segment35 *q=recent35+i;
   if(bytes35+size>MAX_BYTES35){
    if(q->data&&(!p->data||q->age<p->age))p=q;
   }else if(!q->data||(p->data&&q->age<p->age))p=q;
  }
  evict35(p);
 }while(bytes35+size>MAX_BYTES35);
 unsigned char *copy=malloc(size);
 if(!copy){clearRecent35();return;}
 memcpy(copy,src,size);*p=(Segment35){copy,size,++age35,index};bytes35+=size;
}
static void retain35(int index){retainData36(index,block6,len6);}
