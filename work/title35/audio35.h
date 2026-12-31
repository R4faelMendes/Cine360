// Both containers feed the same 48 kHz stereo XAudio bus. Use FAAD channel
// positions: the centre (dialogue) is often the first channel in AAC.
typedef struct {unsigned rate,phase;int left,right,valid;} Rate35;
#ifdef CINE_APP31
static int checkSound35;
#endif
static unsigned audioChannels35,audioRate35,audioErrors35,audioFrames35;
#ifdef CINE_HD_CHECK
static unsigned energyLeft35,energyRight35;
#endif
static short clip35(int x){return x>32767?32767:x< -32768?-32768:(short)x;}
static unsigned output35(Rate35 *state,const NeAACDecFrameInfo *f,const short *pcm){
 unsigned rate=f->samplerate,ch=f->channels;
 if(!pcm||!f->samples)return 0;
 if(!ch||ch>8||rate<8000||rate>96000||f->samples%ch||f->samples/ch>2048){audioErrors35++;return 0;}
 audioChannels35=ch;audioRate35=rate;
 unsigned frames=f->samples/ch;
 int wl[8]={0},wr[8]={0};
 if(ch>2)for(unsigned i=0;i<ch;i++){
  switch(f->channel_position[i]){
   case FRONT_CHANNEL_LEFT:wl[i]=128;break;
   case FRONT_CHANNEL_RIGHT:wr[i]=128;break;
   case FRONT_CHANNEL_CENTER:wl[i]=wr[i]=91;break;
   case SIDE_CHANNEL_LEFT:case BACK_CHANNEL_LEFT:wl[i]=80;break;
   case SIDE_CHANNEL_RIGHT:case BACK_CHANNEL_RIGHT:wr[i]=80;break;
   case BACK_CHANNEL_CENTER:wl[i]=wr[i]=55;break;
   case LFE_CHANNEL:wl[i]=wr[i]=24;break;
   default:wl[i]=wr[i]=64;break;
  }
 }
 if(state->rate!=rate){memset(state,0,sizeof *state);state->rate=rate;}
 static short stereo35[2048*6*2];
 unsigned n=0;
 for(unsigned j=0;j<frames;j++,pcm+=ch){
  int l=pcm[0],r=pcm[ch-1];
  if(ch>2){
   l=r=0;
   for(unsigned i=0;i<ch;i++){l+=wl[i]*pcm[i];r+=wr[i]*pcm[i];}
   l=clip35(l>>8);r=clip35(r>>8);
  }
  if(!state->valid){state->left=l;state->right=r;state->valid=1;}
  state->phase+=48000;
  while(state->phase>=rate){
   state->phase-=rate;
   int t=(int)state->phase;
   int a=l,b=r;
   if(t){a+=((int64_t)(state->left-l)*t)/48000;b+=((int64_t)(state->right-r)*t)/48000;}
   stereo35[2*n]=(short)a;stereo35[2*n+1]=(short)b;n++;
#ifdef CINE_HD_CHECK
   if(a)energyLeft35++;
   if(b)energyRight35++;
#endif
  }
  state->left=l;state->right=r;
 }
 pcm_out(stereo35,n,2);audioFrames35+=n;return n;
}
