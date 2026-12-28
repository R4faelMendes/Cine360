#include "avc/h264bsd_decoder.h"
#define MINIMP4_IMPLEMENTATION
#include "minimp4.h"
static int present(unsigned char *pic,unsigned w,unsigned h,unsigned delay);
typedef struct { FILE *fp; unsigned char *data; size_t len; } Media;
static int remote_read(int64_t,void*,size_t);
static int media_read(int64_t off,void *dst,size_t n,void *user){
 Media *m=user;if(off<0||(uint64_t)off>m->len||n>m->len-off)return 1;
 if(m->fp)return file_read_impl(m->fp,off,dst,n);
 if(!m->data)return remote_read(off,dst,n);
 memcpy(dst,m->data+(size_t)off,n);return 0;
}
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
 ++*count;if(present(pic,w,h,delay))return 7;
 }}
 }
 return 0;
}
static int nal(storage_t *d,const void *src,int size,unsigned delay,int *count){
 if(size<1||size>2097152)return 8;
 unsigned char *b=calloc(1,size+36);if(!b)return 8;
 b[3]=1;memcpy(b+4,src,size);
 int r=feed(d,b,size+4,delay,count);free(b);return r;
}
#include "pcm.h"
static int mp4_video(Media *src){
 Sound snd={0};
 MP4D_demux_t mp={0};if(!MP4D_open(&mp,media_read,src,src->len))return 8;
 unsigned t=0;while(t<mp.track_count&&mp.track[t].object_type_indication!=MP4_OBJECT_TYPE_AVC)t++;
 int r=8,count=0;storage_t *d=NULL;
 if(t==mp.track_count)goto end;
 MP4D_track_t *v=&mp.track[t];unsigned prefix=v->CodecDescription.avc1.lengthSizeMinusOne+1;
 if(prefix>4||!v->timescale)goto end;
 d=h264bsdAlloc();if(!d||h264bsdInit(d,1))goto end;
 int size=0;const unsigned char *sps=MP4D_read_sps(&mp,t,0,&size);
 if(!sps||size<2||sps[1]!=66||nal(d,sps,size,0,&count))goto end;
 const void *pps=MP4D_read_pps(&mp,t,0,&size);if(!pps||nal(d,pps,size,0,&count))goto end;
 r=0;
 start_sound(&snd,&mp);
 for(unsigned j=0;j<v->sample_count&&!r;j++){
 unsigned bytes,dt,pt,dur;int sync;
 int64_t offset=MP4D_frame_offset(&mp,t,j,&bytes,&dt,&pt,&dur,&sync);
 if(!bytes||bytes>2097152){r=8;break;}
 unsigned char *b=malloc(bytes);
 if(!b||media_read(offset,b,bytes,src)){free(b);r=8;break;}
 sync_sound(&snd,src,&mp,((uint64_t)dt+dur)*48000/v->timescale);
 unsigned delay=(unsigned)((uint64_t)dur*1000000/v->timescale);
 for(unsigned i=0;i<bytes&&!r;){
 if(bytes-i<prefix){r=8;break;}
 unsigned len=0;for(unsigned a=0;a<prefix;a++)len=(len<<8)|b[i++];
 if(!len||len>bytes-i){r=8;break;}
 r=nal(d,b+i,len,delay,&count);i+=len;
 }free(b);
 }
end:
 if(snd.dec)NeAACDecClose(snd.dec);
 if(d){h264bsdShutdown(d);h264bsdFree(d);}MP4D_close(&mp);return r?r:count?0:8;
}
// One independent MPEG-TS segment, with AVC Annex B in video PES packets.
static int ts_video(unsigned char *data,size_t len){
 int pid=-1,count=0;size_t out=0;
 if(len%188)return 8;
 for(size_t off=0;off<len;off+=188){
 unsigned char *p=data+off;if(p[0]!=0x47||p[1]&128||p[3]&192)return 8;
 if(!(p[3]&16))continue;
 int id=((p[1]&31)<<8)|p[2];unsigned k=4;if(p[3]&32)k+=1+p[4];
 if(k>=188)continue;
 if(p[1]&64){
 if(k+9>188||p[k]||p[k+1]||p[k+2]!=1||(p[k+3]&240)!=224)continue;
 if(pid<0)pid=id;k+=9+p[k+8];
 }
 if(id==pid&&k<188){memmove(data+out,p+k,188-k);out+=188-k;}
 }
 if(!out)return 8;
 storage_t *d=h264bsdAlloc();if(!d||h264bsdInit(d,1))return 8;
 int r=feed(d,data,out,40000,&count);
 h264bsdShutdown(d);h264bsdFree(d);return r?r:count?0:8;
}





