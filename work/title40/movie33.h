#include "cadence33.h"
// One producer (decoder) and one consumer (presentation). Slots remain
// immutable until the consumer releases them, including its lookahead slot.
enum {SLOTS33=16,PRIME33=10};
typedef struct {
 uint64_t pts;
 U duration,stamp,width,height;
 Planes19 planes;void *ref;
 U pixels[360][640] __attribute__((aligned(128)));
} Picture33;
static Picture33 ringVideo33[SLOTS33];
extern void *holdFrame34(void);
extern void dropFrame34(void*);
static U holds34,vmxFrames34,scaledFrames34,surfaceWidth34,surfaceHeight34;
static void closeBand34(void);
static void displayHD34(const Picture33*,int,int);
static void unpin34(Picture33 *p){if(p->ref){dropFrame34(p->ref);p->ref=NULL;}}
static U canvas33[360][640] __attribute__((aligned(128)));
static int adoptHls33;
static uint64_t seekAt35;
static U seekTimes36[12],seekCount36;
static U seekLatency35,stalls36,drops36,pauses36,clockMiss36,changes36,hits36;
static uint64_t idle36,pressed36;
// A late download and a slow decoder can look identical on the TV.
// Sample ownership only while the clock is actually starved of pictures.
static U fetching37,previewMs37[12],previewCount37,slowestGet37;
static uint64_t waitingNet37,waitingVideo37,worstWait37;
static void account37(uint64_t span){
 if(__atomic_load_n(&fetching37,__ATOMIC_ACQUIRE))waitingNet37+=span;
 else waitingVideo37+=span;
}
static void pump36(void);
#include "spinner40.h"
static U spins40,opening40,initialPreview40;
static void startWait40(void),endWait40(void),spin40(uint64_t);
static U movieThread33,head33,tail33,done33,command33,exit33;
static U stamp33,width33,height33,totalView33;
static U output33,blends33,lateTicks33,waits33,decoded33;
static uint64_t queuedUs33,activeUs33;
static void trace29(const char*,int);
extern int ExCreateThread(U*,U,U*,void*,void*,void*,U);
extern void ExTerminateThread(U);
extern int NtWaitForSingleObjectEx(U,U,U,const int64_t*);
extern int NtClose(U);
static U acquire33(U *ptr){return __atomic_load_n(ptr,__ATOMIC_ACQUIRE);}
static void publish33(U *ptr,U value){__atomic_store_n(ptr,value,__ATOMIC_RELEASE);}
static void clearStats33(void){
 fetching37=previewCount37=slowestGet37=0;
 waitingNet37=waitingVideo37=worstWait37=0;
 seekCount36=0;stalls36=drops36=pauses36=clockMiss36=changes36=hits36=0;idle36=pressed36=0;
 holds34=vmxFrames34=scaledFrames34=surfaceWidth34=surfaceHeight34=0;
 output33=blends33=lateTicks33=waits33=decoded33=0;activeUs33=0;
}
static void report33(void){
 trace29("Video surface width",surfaceWidth34);trace29("Video surface height",surfaceHeight34);
 trace29("Direct VMX frames",vmxFrames34);trace29("Rescaled HD frames",scaledFrames34);
 trace29("Source frames",decoded33);trace29("Clock ticks",output33);trace29("Held ticks",holds34);
 trace29("Intermediate frames",blends33);trace29("Missed 60Hz ticks",lateTicks33);
 for(U i=0;i<previewCount37;i++)trace29("Seek preview ms",previewMs37[i]);
 for(U i=0;i<seekCount36;i++)trace29("Seek to motion ms",seekTimes36[i]);
 trace29("Starved network ms",(U)(waitingNet37/1000));
 trace29("Starved video ms",(U)(waitingVideo37/1000));
 trace29("Longest starvation ms",(U)(worstWait37/1000));
 trace29("Slowest segment GET ms",slowestGet37);
 trace29("HLS changes",changes36);trace29("Segment cache hits",hits36);
 trace29("Rebuffers",waits33);trace29("Active display ms",(int)(activeUs33/1000));
 if(activeUs33)trace29("Clock Hz x100",(int)((uint64_t)output33*100000000/activeUs33));
}
// Compositing directly into the GPU tile saves a second 900 KiB pass.
static void compositeDisplay33(U*,U*,U);
static U displayLoop33(void *arg){
 (void)arg;
 U head=0,prev=previous,cut=0,lastPair=~0u,lastSource=~0u;
 uint64_t base=0,ticks=0,epoch=0,active=0;
 U priming=seekAt35?8:PRIME33;
 uint64_t nextSpin=now()+33000;
 int painted40=0;
 uint64_t stuck=0,sample=0;
 int preview=0;
 int started=0,waiting=1,paintPause=0,priorBar=-1;
#ifdef CINE_STREAM_CHECK
 static int step;
#endif
 for(;;){
  U tail=acquire33(&tail33),done=acquire33(&done33);
  if(done==2||(done&&tail==head))break;
  U k=keys(),edge=k&~prev;prev=k;
#ifdef CINE_STREAM_CHECK
  if(!step&&output33>=60){edge=8;step++;}
  else if(step==1&&output33>=120){edge=4;step++;}
#endif
  if(k&0x2000){publish33(&command33,1);break;}
  if((edge&0x30c)&&totalView33&&started){
   pressed36=now();publish33(&command33,(edge&0x104)?2:3);break;
  }
  uint64_t clock=now();
  if(started&&!waiting&&(edge&0x1010)){
   publish33(&pauses36,acquire33(&pauses36)+1);
   paused=!paused;overlay30=clock+3000000;paintPause=paused;
   if(!paused){base=clock-instant33(ticks);if(!waiting)active=clock;}
   else if(active){activeUs33+=clock-active;active=0;}
  }
  if(edge&3)overlay30=clock+3000000;
  if(paused&&!paintPause){pause_ms(8);continue;}
  if(stuck&&clock>=sample){account37(clock-sample);sample=clock;}
  if(!done&&waiting&&tail-head<priming){
   // Give immediate visual feedback. Hold audio and presentation time
   // until the same safety margin as a normal start is available.
   if(!started&&!preview&&head<tail&&(seekAt35||opening40)){
    if(!seekAt35&&ringVideo33[head%SLOTS33].height<=720)priming=8;
    Picture33 *first=&ringVideo33[head%SLOTS33];
    stamp33=first->stamp;width33=first->width;height33=first->height;
    if(first->ref)displayHD34(first,1,0);
    else draw_display(&first->pixels[0][0],640,360);
    preview=1;painted40=0;nextSpin=clock+150000;
    if(seekAt35){
     U at=previewCount37<12?previewCount37++:11;
     previewMs37[at]=(U)((now()-seekAt35)/1000);
    }else if(playStart31&&!initialPreview40)initialPreview40=(U)((now()-playStart31)/1000)+1;
   }
   if(clock>=nextSpin&&(!stuck||clock-stuck>=135000)&&(stuck||opening40||seekAt35)){
    spin40(clock);painted40=1;nextSpin=clock+33000;
   }
   pause_ms(1);continue;
  }
  if(head==tail){pause_ms(1);continue;}
  if(waiting){
   if(stuck){
    if(clock>stuck&&clock-stuck>worstWait37)worstWait37=clock-stuck;
    stuck=0;
    if(head+1<tail){
     unpin34(&ringVideo33[head%SLOTS33]);publish33(&head33,++head);
    }else if(done)break;
   }
   waiting=0;started=1;base=clock;ticks=0;epoch=ringVideo33[head%SLOTS33].pts;
   // Start the A/V clock when the first surface is actually ready.
  }
  if(clock<base){pause_ms(1);continue;}
  uint64_t due=base+instant33(ticks);
  if(clock<due&&!paintPause){pause_ms(1);continue;}
  // Do not burst frames after an OS stall. Keep the next tick on the same grid.
  if(!paintPause&&clock>due+19000){
   U late=(U)((clock-due)*60/1000000);
   lateTicks33+=late;publish33(&clockMiss36,lateTicks33);ticks+=late;
  }
  uint64_t pos=epoch+instant33(ticks);
  while(head+1<tail&&ringVideo33[(head+1)%SLOTS33].pts<=pos){
   if(head!=lastSource)publish33(&drops36,++missed32);
   unpin34(&ringVideo33[head%SLOTS33]);head++;publish33(&head33,head);
  }
  Picture33 *a=&ringVideo33[head%SLOTS33];
  if(pos>=a->pts+a->duration&&head+1==tail){
   if(done)break;
   // One last picture can still be on time. Starve only once it expires.
   publish33(&stalls36,++waits33);waiting=1;buffering33=1;stuck=sample=clock;priming=12;
   if(active){activeUs33+=clock-active;active=0;}
   pause_ms(1);continue;
  }
  stamp33=a->stamp;width33=a->width;height33=a->height;
  int bar=paused||clock<overlay30;
  if(a->ref){
   displayHD34(a,bar,!painted40&&((preview&&bar)||(head==lastSource&&bar==priorBar&&!paintPause)));
  }else{
   surfaceWidth34=640;surfaceHeight34=360;
   Picture33 *b=head+1<tail?&ringVideo33[(head+1)%SLOTS33]:a;
   if(b->ref)b=a;
   if(head!=lastPair&&b!=a){
    lastPair=head;cut=cut33(&a->pixels[0][0],&b->pixels[0][0]);
   }
   U mix=b==a||cut?0:phase33(pos-a->pts,a->duration);
   if(mix&&mix<256)blends33++;
   U *left=&a->pixels[0][0],*right=&b->pixels[0][0];
   if(bar){
    compose33(&canvas33[0][0],left,right,mix);
    paint31=-1;bar30();paint31=0;
    draw_display(&canvas33[0][0],640,360);
   }else compositeDisplay33(left,right,mix);
  }
  if(!ticks&&!paintPause){
   base=active=now();buffering33=0;priming=PRIME33;
   if(seekAt35){seekLatency35=(U)((base-seekAt35)/1000)+1;seekAt35=0;}
   if(!output33&&bar)overlay30=base+3000000;
  }
  preview=0;priorBar=bar;painted40=0;
  if(playStart31&&!firstFrame31)firstFrame31=(U)((now()-playStart31)/1000)+1;
  if(head!=lastSource){shown32++;lastSource=head;}
  if(!paintPause){output33++;ticks++;}
  paintPause=0;
 }
 if(stuck){
  uint64_t end=now();
  if(end>=sample)account37(end-sample);
  if(end>stuck&&end-stuck>worstWait37)worstWait37=end-stuck;
 }
 if(active)activeUs33+=now()-active;
 closeBand34();
 publish33(&exit33,1);return 0;
}
static void startEntry33(U (*entry)(void*),void *ctx){ExTerminateThread(entry(ctx));}
static int startMovie33(void){
 if(movieThread33)return 0;
 endWait40();
 head33=tail33=done33=command33=exit33=0;queuedUs33=0;totalView33=total30;
 previous=keys();paused=0;buffering33=1;overlay30=now()+3000000;
 U id=0;
 // XSDK thread mask in the top byte. Worker 2 is distinct from the I/O worker (4).
 int rc=ExCreateThread(&movieThread33,1024*1024,&id,(void*)startEntry33,(void*)displayLoop33,NULL,0x04000000);
 if(rc<0)rc=ExCreateThread(&movieThread33,1024*1024,&id,(void*)startEntry33,(void*)displayLoop33,NULL,0);
 if(rc<0||!movieThread33){movieThread33=0;buffering33=0;trace29("Display thread error",rc);return 1;}
 return 0;
}
static void stopMovie33(int drain){
 if(!movieThread33){buffering33=0;return;}
 publish33(&done33,drain?1:2);
 // Never hand the dashboard or the next movie buffers still in use.
 int wait=NtWaitForSingleObjectEx(movieThread33,0,0,NULL);
 if(wait){trace29("Display wait",wait);while(!acquire33(&exit33))pause_ms(1);}
 NtClose(movieThread33);movieThread33=0;
 for(U i=0;i<SLOTS33;i++)unpin34(&ringVideo33[i]);
 U cmd=acquire33(&command33);
 if(seekLatency35){
  if(seekCount36<12)seekTimes36[seekCount36++]=seekLatency35-1;
  else seekTimes36[11]=seekLatency35-1;
  seekLatency35=0;
 }
 if(cmd>=2){seekAt35=pressed36;jump30=cmd==2?-1:1;current30=stamp33;if(opening40)startWait40();}
 paused=0;buffering33=cmd?1:0;
}
static int commandPending37(void){
 return movieThread33&&acquire33(&command33);
}
static int queueFrame34(U delay,int advance,const Planes19 *pic){
 if(!movieThread33&&startMovie33())return 1;
 if(delay<10000||delay>200000)delay=40000;
 U tail=acquire33(&tail33);
 if(adoptHls33&&!acquire33(&command33))pump36();
 if(tail-acquire33(&head33)>=SLOTS33){
  uint64_t begin=now();
  while(tail-acquire33(&head33)>=SLOTS33&&!acquire33(&command33))pause_ms(1);
  idle36+=now()-begin;
 }
 if(acquire33(&command33)){stopMovie33(0);return 1;}
 Picture33 *slot=&ringVideo33[tail%SLOTS33];
 slot->pts=queuedUs33;slot->duration=delay;slot->stamp=current30;
 slot->width=sourceWidth30;slot->height=sourceHeight30;
 if(pic){
  slot->ref=holdFrame34();if(!slot->ref){trace29("Video frame allocation",1);stopMovie33(0);return 1;}
  slot->planes=*pic;
 }else memcpy(slot->pixels,light32,sizeof light32);
 queuedUs33+=delay;decoded33++;
 if(advance&&total30)current30+=delay/1000;
 publish33(&tail33,tail+1);return 0;
}

static int enqueue33(U delay,int advance){return queueFrame34(delay,advance,NULL);}
