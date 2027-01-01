// Only the current presentation owner may update a surface. While the
// menu waits on synchronous TLS, a temporary thread owns the front page.
// The movie joins it before taking over. No worker runs during playback.
static void spin40(uint64_t clock){
 Screen28 *s=&video28;
 if(!s->owned||!s->frames||s->guide||s->w<320||s->h<200)return;
 U r=s->h/20,phase=(U)(clock/3500)&255;
 VideoPtr28 dst=s->page[s->back^1];
 for(int y=-(int)r;y<=(int)r;y++)for(int x=-(int)r;x<=(int)r;x++){
  if((U)(x*x+y*y)>r*r)continue;
  U p=address34(s->w/2+x,s->h/2+y,s->pitch);
  dst[p]=(wheelPixel40(x,y,(int)r,phase)<<8)|255;
 }
 drain28();
 if(s->active&&(s->w==1280||s->w==1920||s->w==640||
     (s->scalable&&s->w>=640&&!(s->w%32)&&s->h==s->w/16*9))){
  s->back^=1;present31(&frame[0][0],s->w,s->h,1);
 }
 spins40++;
}
static U stopSpin40,exited40,thread40;
static U animate40(void *ctx){
 (void)ctx;
 uint64_t next=now()+33000;
 while(!acquire33(&stopSpin40)){
  uint64_t t=now();
  if(t>=next){spin40(t);next=t+33000;}
  pause_ms(4);
 }
 publish33(&exited40,1);return 0;
}
static void startWait40(void){
 if(thread40||movieThread33)return;
 stopSpin40=exited40=0;
 U id=0;
 int rc=ExCreateThread(&thread40,256*1024,&id,(void*)startEntry33,(void*)animate40,NULL,0);
 if(rc<0||!thread40){thread40=0;trace29("Loading thread error",rc);}
}
static void endWait40(void){
 if(!thread40)return;
 publish33(&stopSpin40,1);
 if(NtWaitForSingleObjectEx(thread40,0,0,NULL))while(!acquire33(&exited40))pause_ms(1);
 NtClose(thread40);thread40=0;
}
