// Diagnostic build only. Generated locally with FFmpeg testsrc2. No user data.
extern const unsigned char clip1080[],end1080[],clip720[],end720[],clipWide[],endWide[],clipCrop[],endCrop[],clipAV[],endAV[];
static int checkColor34(void){
 static unsigned char luma[64] __attribute__((aligned(128)));
 static unsigned char u[16] __attribute__((aligned(128))),v[16] __attribute__((aligned(128)));
 static U out[1024] __attribute__((aligned(128)));
 for(U i=0;i<64;i++)luma[i]=(unsigned char)(i*37+7);
 for(U i=0;i<16;i++){u[i]=(unsigned char)(i*17);v[i]=(unsigned char)(235-i*13);}
 Planes19 p={{luma,u,v},{32,16,16}};
 extern void videoVMX34(const Planes19*,unsigned char*,unsigned,unsigned,unsigned,int,unsigned);
 videoVMX34(&p,(unsigned char*)out,32,2,0,1,32);
 int bad=0;
 for(int y=0;y<2;y++)for(int x=0;x<32;x++){
  U px=out[(x/8)*16+(x&3)+(x&4)*2+y*4];
  int L=(luma[y*32+x]-16)*298+128,U0=u[x/2]-128,V0=v[x/2]-128;
  int rgb[]={clamp8((L+459*V0)>>8),clamp8((L-55*U0-136*V0)>>8),clamp8((L+541*U0)>>8)};
  if((px&255)!=255)bad++;
  for(int k=0;k<3;k++){int diff=(int)((px>>(8+k*8))&255)-rgb[k];if(diff>2||diff< -2)bad++;}
 }
 return bad;
}
static void sampleHD34(const unsigned char *begin,const unsigned char *end,U height){
 U bytes=(U)((uintptr_t)end-(uintptr_t)begin);
 if(!bytes||bytes>sizeof backing31-64)return;
 trace29("Fixture height",height);trace29("Fixture bytes",bytes);
 len6=bytes;memcpy(block6,begin,bytes);total30=4000;current30=0;adoptHls33=1;
 clearStats33();startStats32();playStart31=now();firstFrame31=0;
 int r=segment6();stopMovie33(!r);
 extern int threads34(void);trace29("FFmpeg frame workers",threads34());
 trace29("Fixture result",r);trace29("Decoded width",sourceWidth30);trace29("Decoded height",sourceHeight30);
 trace29("First frame ms",firstFrame31);trace29("Source frames drawn",shown32);
 trace29("Source frames missed",missed32);report33();
 close9();total30=0;playStart31=0;adoptHls33=0;
}
// Reuse one four-second TS with a centre-channel AAC test tone in three consecutive segments.
// Keep the same display clock, as in normal VOD playback.
static void sequence34(void){
 U bytes=(U)((uintptr_t)endAV-(uintptr_t)clipAV);
 if(!bytes||bytes>sizeof backing31-64){trace29("AV input error",1);return;}
 audioErrors35=0;log6("AV test 1080p30 start\r\n");
 void *h=NULL;
 played=queued=paused=0;buffering33=1;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 else{trace29("AV registration error",1);return;}
 total30=12000;adoptHls33=1;clearStats33();startStats32();playStart31=now();firstFrame31=0;
 int r=0;
 for(U i=0;i<3&&!r;i++){
  len6=bytes;memcpy(block6,clipAV,bytes);current30=i*4000;
  checkSound35=i==0;r=segment6();trace29("AV segment result",r);
 }
 stopMovie33(!r);
 if(!r)for(int i=0;i<20&&played!=queued;i++)pause_ms(5);
 handle=NULL;pause_ms(20);XAudioUnregisterRenderDriverClient(h);
 trace29("AV decoded width",sourceWidth30);trace29("AV decoded height",sourceHeight30);
 trace29("AAC input Hz",audioRate35);trace29("AAC channels",audioChannels35);
 trace29("Audio errors",audioErrors35);trace29("Nonzero left",energyLeft35);trace29("Nonzero right",energyRight35);
 trace29("AV drawn",shown32);trace29("AV missed",missed32);
 trace29("AV queued",queued);trace29("AV submitted",played);report33();
 close9();total30=0;playStart31=0;adoptHls33=0;
}
// Test both causes of a depleted video queue, one delay per boundary.
static void stallTest37(void){
 U bytes=(U)((uintptr_t)endCrop-(uintptr_t)clipCrop);
 if(!bytes||bytes>sizeof backing31-64)return;
 log6("Synthetic network and decoder waits start\r\n");
 total30=12000;adoptHls33=1;clearStats33();startStats32();firstFrame31=0;
 int r=0;
 for(U i=0;i<3&&!r;i++){
  if(i){
   publish33(&fetching37,i==1);
   pause_ms(960);
   publish33(&fetching37,0);
  }
  len6=bytes;memcpy(block6,clipCrop,bytes);current30=i*4000;
  r=segment6();
 }
 stopMovie33(!r);
 trace29("Stall spinner updates",spins40);
 trace29("Injected network wait ms",(U)(waitingNet37/1000));
 trace29("Injected video wait ms",(U)(waitingVideo37/1000));
 trace29("Recovered from both waits",!r&&waitingNet37>100000&&waitingVideo37>100000&&stamp33>11500);
 close9();total30=0;adoptHls33=0;
}
static void benchMp439(void){
 U size=(U)((uintptr_t)mp4End39-(uintptr_t)mp4Start39);
 if(size<=2*CHUNK||launch31()){trace29("MP4 setup error",1);return;}
 worker31=1;media_length=size;offset5=0;loaded5=OPEN_BYTES40;memcpy(range_data,mp4Start39,loaded5);
 Media m={0,0,size};adoptHls33=0;clearStats33();startStats32();firstFrame31=0;
 opening40=1;initialPreview40=0;
 playStart31=now();begin39(TEST_FILE39);schedule39();
 int rc=play_media(&m);
 endWait40();opening40=0;trace29("MP4 preview ms",initialPreview40?initialPreview40-1:0);
 trace29("MP4 synthetic result",rc);trace29("MP4 first frame",firstFrame31);
 trace29("MP4 display frames",shown32);trace29("MP4 last stamp",stamp33);
 trace29("MP4 prefetch hits",aheadHits39);trace29("MP4 blocking reads",blocking39);
 trace29("MP4 read wait ms",wait39);trace29("MP4 stalls",stalls36);
 trace29("MP4 submitted samples",played);
 trace29("MP4 test shutdown",shutdown31());worker31=0;
}
static void benchmark34(void){
 log6("VMX color test start\r\n");
 trace29("Color errors",checkColor34());
 unsigned errors=0;
 for(U i=1;i<257;i++){
  unsigned char *p=malloc(i);
  if(!p){errors++;break;}
  memset(p,77,i);
  unsigned char *q=realloc(p,i+7);
  if(!q){errors++;free(p);break;}
  if(((uintptr_t)q&15)||q[0]!=77||q[i-1]!=77)errors++;
  free(q);
 }
 trace29("Heap errors",errors);
 sampleHD34(clip1080,end1080,1080);
 sampleHD34(clip720,end720,720);
 sampleHD34(clipWide,endWide,720);
 sampleHD34(clipCrop,endCrop,480);
 len6=(U)((uintptr_t)end720-(uintptr_t)clip720);
 if(len6<=sizeof backing31-64){
  memcpy(block6,clip720,len6);checkSound35=1;
  int r=segment6();trace29("Missing audio rejected",r==26);
  stopMovie33(0);close9();checkSound35=0;
 }
 sequence34();stallTest37();benchMp439();
 log6("HD check done\r\n");
}
