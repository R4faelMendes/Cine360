#include "planes19.h"
int open9(void);
void lightDecode32(int);
int segment_start22(void);
void close9(void);
int decode9(unsigned char*,int,Render9,unsigned,int*);
static int render9(const Planes19 *pic,unsigned w,unsigned h,unsigned us,int *count){

#ifdef PROBE9
 return 1;
#endif
 ++*count;unsigned t=timeline6(*count,us);play_audio6(*count,t);
#ifdef CINE_APP31
 // The presentation thread handles late frames without slowing decode or AAC.
 if(w>=640||h>360){
  sourceWidth30=w;sourceHeight30=h;
  return queueFrame34(t,adoptHls33,pic);
 }
 return convert19(pic,w,h)||enqueue33(t,adoptHls33);
#else
 // Keep decoding and feeding AAC. Skip at most one display update when late.
 static int skipped;
 if(*count==1)skipped=0;
 if(!skipped&&!paused&&*count>1&&t>=10000&&t<=50000&&now()>nextframe+t){
 U k=keys();if(k&0x2000)return 1;
 if(!(k&0x131f)){nextframe+=t;
skipped=1;return 0;}
 }
 skipped=0;

#ifdef TEST_TRANSPORT
 static unsigned char packed[1920*1080*3/2];
 unsigned char *dst=packed;
 for(int i=0;i<3;i++)for(unsigned y=0;y<(i?h/2:h);y++){
 unsigned n=i?w/2:w;memcpy(dst,pic->data[i]+(int)y*pic->stride[i],n);dst+=n;
 }
 return present(packed,w,h,t);
#else
 return convert19(pic,w,h)||show19(t);
#endif
#endif
}
