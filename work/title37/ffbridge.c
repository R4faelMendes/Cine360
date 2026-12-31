#include "libavcodec/avcodec.h"
#include "libavutil/log.h"
#include <string.h>
#include "planes19.h"
#include "libavutil/buffer.h"
#ifdef STATS23
unsigned allocated23,reused23;
#endif
static AVCodecContext *ctx9;
static AVFrame *image9;
static AVPacket *packet9;
static AVCodecParserContext *parser9;

// A retained reference keeps the original aligned planes alive across
// avcodec_receive_frame() calls, including the drain at an HLS boundary.
void *holdFrame34(void){return image9?av_frame_clone(image9):NULL;}
void dropFrame34(void *ref){AVFrame *f=ref;av_frame_free(&f);}
// 1 skips deblocking of non-reference pictures. 2 trades some detail for
// CPU time on an overloaded stream without dropping AAC or video packets.
int threads34(void){return ctx9&&(ctx9->active_thread_type&FF_THREAD_FRAME)?ctx9->thread_count:1;}
void lightDecode32(int enabled){
 if(ctx9)ctx9->skip_loop_filter=enabled>1?AVDISCARD_ALL:enabled?AVDISCARD_NONREF:AVDISCARD_DEFAULT;
}
void close9(void){
 if(parser9)av_parser_close(parser9);
 parser9=NULL;
 av_packet_free(&packet9);av_frame_free(&image9);avcodec_free_context(&ctx9);
#ifdef __powerpc__
 extern void releaseEvents34(void);releaseEvents34();
#endif
}
static void quiet9(void *a,int b,const char *c,va_list d){(void)a;(void)b;(void)c;(void)d;}
static int openAttempt34(int workers){
 av_log_set_callback(quiet9);
 av_log_set_level(AV_LOG_QUIET);
 const AVCodec *codec=avcodec_find_decoder(AV_CODEC_ID_H264);
 if(!codec)return 8;
 ctx9=avcodec_alloc_context3(codec);
 image9=av_frame_alloc();packet9=av_packet_alloc();
 parser9=av_parser_init(AV_CODEC_ID_H264);
 if(ctx9&&image9&&packet9&&parser9){
#ifdef __powerpc__
 ctx9->thread_count=workers;ctx9->thread_type=workers>1?FF_THREAD_FRAME:0;
 ctx9->skip_loop_filter=AVDISCARD_NONREF;
#else
 ctx9->thread_count=workers;ctx9->thread_type=0;
#endif
 ctx9->max_pixels=1984*1120;
 if(avcodec_open2(ctx9,codec,NULL)>=0)return 0;
 }
 close9();return 8;
}
int open9(void){
#ifdef __powerpc__
 if(!openAttempt34(5))return 0;
#endif
 return openAttempt34(1);
}
// Each HLS segment is drained independently. Never reuse state across titles.
int segment_start22(void){
 if(!ctx9)return open9();
 avcodec_flush_buffers(ctx9);
 av_frame_unref(image9);
 if(parser9)av_parser_close(parser9);
 parser9=av_parser_init(AV_CODEC_ID_H264);
 if(!parser9){close9();return 8;}
 return 0;
}
static int submit9(unsigned char *buf,int size,Render9 render,unsigned us,int *count){
 if(size){
 // Never overwrite data still referenced by the decoder.
 if(packet9->buf&&packet9->data==packet9->buf->data&&
    packet9->buf->size>=(size_t)size+AV_INPUT_BUFFER_PADDING_SIZE&&av_buffer_is_writable(packet9->buf)){
 packet9->size=size;
 memset(packet9->data+size,0,AV_INPUT_BUFFER_PADDING_SIZE);
#ifdef STATS23
 reused23++;
#endif
 }else{
 av_packet_unref(packet9);
 if(av_new_packet(packet9,size)<0)return 8;
#ifdef STATS23
 allocated23++;
#endif
 }
 memcpy(packet9->data,buf,size);
 }
 if(avcodec_send_packet(ctx9,size?packet9:NULL)<0)return 8;
 for(;;){
 int r=avcodec_receive_frame(ctx9,image9);
 if(r==AVERROR(EAGAIN)||r==AVERROR_EOF)return 0;
 if(r<0)return 8;
 unsigned w=image9->width,h=image9->height;
 if(!w||!h||w>1920||h>1080||(w&1)||(h&1)||(image9->format!=AV_PIX_FMT_YUV420P&&image9->format!=AV_PIX_FMT_YUVJ420P))return 8;
 Planes19 planes;
 for(int i=0;i<3;i++){
 int stride=image9->linesize[i],cols=(int)(i?w/2:w);
 if(!image9->data[i]||stride>65536||stride< -65536||(stride<cols&&stride> -cols)){
 av_frame_unref(image9);return 8;
 }
 planes.data[i]=image9->data[i];planes.stride[i]=stride;
 }
 int stop=render(&planes,w,h,us,count);
 av_frame_unref(image9);
 if(stop)return 7;
 }
}
int decode9(unsigned char *data,int len,Render9 render,unsigned us,int *count){
 int flush=!len;
 do{
 unsigned char *p=NULL;int size=0;
 int n=av_parser_parse2(parser9,ctx9,&p,&size,data,len,AV_NOPTS_VALUE,AV_NOPTS_VALUE,-1);
 if(n<0||n>len||(!n&&len&&!size))return 8;
 if(size){int r=submit9(p,size,render,us,count);if(r)return r;}
 if(n){data+=n;len-=n;}
 }while(len);
 return flush?submit9(NULL,0,render,us,count):0;
}
#ifdef __powerpc__
#include <stdio.h>
#undef stderr
FILE *const stderr=NULL;
int *__errno_location(void){static int code;return &code;}
#endif

#ifdef __powerpc__
extern void XeCryptRandom(void*,unsigned);
unsigned av_get_random_seed(void){unsigned x;XeCryptRandom(&x,sizeof x);return x;}
#else
#include <windows.h>
#include <bcrypt.h>
unsigned av_get_random_seed(void){unsigned x=0;BCryptGenRandom(NULL,(unsigned char*)&x,sizeof x,BCRYPT_USE_SYSTEM_PREFERRED_RNG);return x;}
#endif


