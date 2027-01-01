#include "neaacdec.h"
static void pcm_out(short *pcm,unsigned frames,unsigned channels);
#include "audio35.h"
typedef struct {NeAACDecHandle dec;unsigned track,index,rate;uint64_t samples;Rate35 conversion;} Sound;
static void start_sound(Sound *s,MP4D_demux_t *mp){
#ifdef PT38_ONLY
 unsigned tracks=0;
 for(unsigned i=0;i<mp->track_count;i++)if(mp->track[i].object_type_indication==0x40)tracks++;
#endif
 for(unsigned i=0;i<mp->track_count;i++){
 MP4D_track_t *a=mp->track+i;
 if(a->object_type_indication!=0x40||!a->dsi||a->dsi_bytes<2||a->dsi[0]>>3!=2)continue;
#ifdef PT38_ONLY
 if(!track38(language38(a->language),tracks))continue;
#endif
 s->dec=NeAACDecOpen();if(!s->dec)return;
 unsigned long rate=0;unsigned char channels=0;
 if(NeAACDecInit2(s->dec,a->dsi,a->dsi_bytes,&rate,&channels)==0&&rate>=8000&&rate<=96000&&channels&&channels<=8){s->rate=rate;s->track=i;return;}
 NeAACDecClose(s->dec);s->dec=NULL;
 }
}
static void sync_sound(Sound *s,Media *src,MP4D_demux_t *mp,uint64_t until){
 if(!s->dec)return;
 for(int k=0;k<6&&s->samples<until&&s->index<mp->track[s->track].sample_count;k++){
 unsigned n,dt,pt,dur;int sync;
 int64_t off=MP4D_frame_offset(mp,s->track,s->index++,&n,&dt,&pt,&dur,&sync);
 static unsigned char buf[16384+64];if(!n||n>16384||media_read(off,buf,n,src))break;
 memset(buf+n,0,64);NeAACDecFrameInfo fi={0};
 short *pcm=NeAACDecDecode(s->dec,&fi,buf,n);
 if(fi.error){audioErrors35++;continue;}
 s->samples+=output35(&s->conversion,&fi,pcm);
 }
}
