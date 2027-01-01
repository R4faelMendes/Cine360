#include "avc/h264bsd_decoder.h"
#define MINIMP4_IMPLEMENTATION
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-variable"
#include "minimp4.h"
#pragma GCC diagnostic pop
static int present(unsigned char *pic,unsigned w,unsigned h,unsigned delay);
typedef struct { FILE *fp; unsigned char *data; size_t len; } Media;
static int remote_read(int64_t,void*,size_t);
static int media_read(int64_t off,void *dst,size_t n,void *user){
 Media *m=user;if(off<0||(uint64_t)off>m->len||n>m->len-off)return 1;
#ifdef TEST_TRANSPORT
 if(m->fp)return file_read_impl(m->fp,off,dst,n);
#endif
 if(!m->data)return remote_read(off,dst,n);
 memcpy(dst,m->data+(size_t)off,n);return 0;
}
static void play_audio6(unsigned,unsigned);
static U timeline6(U,U);
#include "ff9.h"
static int feed(storage_t *dec,unsigned char *p,unsigned n,unsigned delay,int *count){
 unsigned tries=0;
 while(n){
 u32 read=0,status=h264bsdDecode(dec,p,n,*count,&read);
 if(status>=H264BSD_ERROR||read>n||(!read&&++tries>3))return 8;
 if(read)tries=0;
 p+=read;n-=read;
 if(status==H264BSD_PIC_RDY){
 u32 id,key,errors;u8 *pic;
 while((pic=h264bsdNextOutputPicture(dec,&id,&key,&errors))){
 unsigned w=h264bsdPicWidth(dec)*16,h=h264bsdPicHeight(dec)*16;
 if(!w||!h||w>720||h>576)return 8;
 ++*count;U interval=timeline6(*count,delay);play_audio6(*count,interval);if(present(pic,w,h,interval))return 7;
 }}
 }
 return 0;
}
static int nal(storage_t *d,const void *src,int size,unsigned delay,int *count){
 if(size<1||size>2097152)return 8;
 unsigned char *b=calloc(1,size+68);if(!b)return 8;
 b[3]=1;memcpy(b+4,src,size);
 int r=d?feed(d,b,size+4,delay,count):decode9(b,size+4,render9,delay,count);free(b);return r;
}
#if defined(CINE_APP31) && !defined(CINE_HD_CHECK) && !defined(CINE_STREAM_CHECK)
#define PT38_ONLY
#include "language38.h"
#endif
#include "pcm.h"
static int mp4_video(Media *src){
 Sound snd={0};
 unsigned char *sample39=NULL;unsigned capacity39=0;
 MP4D_demux_t mp={0};if(!MP4D_open(&mp,media_read,src,src->len))return 8;
 unsigned t=0;while(t<mp.track_count&&mp.track[t].object_type_indication!=MP4_OBJECT_TYPE_AVC)t++;
 int ff=0;unsigned last=40000;int r=8,count=0;storage_t *d=NULL;
 if(t==mp.track_count)goto end;
 MP4D_track_t *v=&mp.track[t];unsigned prefix=v->CodecDescription.avc1.lengthSizeMinusOne+1;
 if(prefix>4||!v->timescale)goto end;

 int size=0;const unsigned char *sps=MP4D_read_sps(&mp,t,0,&size);
 if(!sps||size<2)goto end;
 if(sps[1]==66&&src->data){d=h264bsdAlloc();if(!d||h264bsdInit(d,1))goto end;}
 else{if(open9())goto end;ff=1;
#ifdef CINE_APP31
 lightDecode32(1);
#endif
 }
 if(nal(d,sps,size,0,&count))goto end;
 const void *pps=MP4D_read_pps(&mp,t,0,&size);if(!pps||nal(d,pps,size,0,&count))goto end;
 r=0;
 start_sound(&snd,&mp);
#ifdef CINE_APP31
 if(!snd.dec){audioErrors35++;r=26;goto end;}
#endif
#ifdef CINE_HD
 if(v->sample_count){unsigned z,pts,u,dur;int key;MP4D_frame_offset(&mp,t,v->sample_count-1,&z,&u,&pts,&dur,&key);total30=(U)(((uint64_t)u+dur)*1000/v->timescale);}
#endif
 unsigned first37=0;
#ifdef CINE_APP31
 if(resumeMs37&&resumeMs37<total30&&ff){
  unsigned lo=0,hi=v->sample_count,bytes,dt,pt,dur;int sync;
  while(lo+1<hi){
   unsigned k=lo+(hi-lo)/2;
   MP4D_frame_offset(&mp,t,k,&bytes,&dt,&pt,&dur,&sync);
   if((uint64_t)dt*1000/v->timescale<=resumeMs37)lo=k;else hi=k;
  }
  for(unsigned k=lo;k;k--){
   MP4D_frame_offset(&mp,t,k,&bytes,&dt,&pt,&dur,&sync);
   if(sync){
    first37=k;snd.samples=(uint64_t)dt*48000/v->timescale;
    snd.index=(unsigned)(snd.samples*snd.rate/(48000u*1024u));
    NeAACDecPostSeekReset(snd.dec,1);break;
   }
  }
 }
#endif
 for(unsigned j=first37;j<v->sample_count&&!r;j++){
 unsigned bytes,dt,pt,dur;int sync;
 int64_t offset=MP4D_frame_offset(&mp,t,j,&bytes,&dt,&pt,&dur,&sync);
 if(!bytes||bytes>2097152){r=8;break;}
 // Retain one padded sample buffer instead of allocating two buffers per picture.
 if(bytes>capacity39){
  unsigned cap=65536;while(cap<bytes)cap*=2;
  unsigned char *larger=malloc(cap+64);
  if(!larger){r=8;break;}
  free(sample39);sample39=larger;capacity39=cap;
 }
 unsigned char *b=sample39;
 if(media_read(offset,b,bytes,src)){r=8;break;}
 memset(b+bytes,0,64);
 #ifdef CINE_HD
 current30=(U)((uint64_t)dt*1000/v->timescale);
#endif
 sync_sound(&snd,src,&mp,((uint64_t)dt+dur)*48000/v->timescale);
 unsigned delay=(unsigned)((uint64_t)dur*1000000/v->timescale);
 last=delay;
 for(unsigned i=0;i<bytes&&!r;){
 if(bytes-i<prefix){r=8;break;}
 unsigned len=0;for(unsigned a=0;a<prefix;a++)len=(len<<8)|b[i++];
 if(!len||len>bytes-i){r=8;break;}
 if(ff&&prefix==4){
  // Replace the big-endian MP4 length with an Annex B start code in place.
  b[i-4]=b[i-3]=b[i-2]=0;b[i-1]=1;
 }else r=nal(d,b+i,len,delay,&count);
 i+=len;
 }
 if(!r&&ff&&prefix==4)r=decode9(b,(int)bytes,render9,delay,&count);
#ifdef CINE_HD
 if(r==7&&jump30&&ff){
 int dir=jump30;jump30=0;unsigned target=dir<0?(current30>10000?current30-10000:0):current30+10000;
 unsigned k=j;
 while(1){
 if(dir>0){if(k+1>=v->sample_count)break;k++;}else if(k)k--;
 MP4D_frame_offset(&mp,t,k,&bytes,&dt,&pt,&dur,&sync);
 unsigned stamp=(unsigned)((uint64_t)dt*1000/v->timescale);
 if(!k||(sync&&(dir>0?stamp>=target:stamp<=target))){
 if(segment_start22())break;
 if(snd.dec){snd.samples=(uint64_t)stamp*48;snd.index=(unsigned)((uint64_t)stamp*snd.rate/1024000);snd.conversion=(Rate35){0};NeAACDecPostSeekReset(snd.dec,1);}
 queued=played;
#ifndef CINE_APP31
 nextframe=now();
#endif
 j=k-1;r=0;break;
 }
 }
 }
#endif
 }
if(!r&&ff)r=decode9(NULL,0,render9,last,&count);
end:
 free(sample39);
 if(ff)close9();
 if(snd.dec)NeAACDecClose(snd.dec);
 if(d){h264bsdShutdown(d);h264bsdFree(d);}MP4D_close(&mp);return r?r:count?0:8;
}

