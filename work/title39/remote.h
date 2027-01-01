static int check(void);
#ifdef CINE_APP31
#include "rangecache39.h"
#else
static int remote_read(int64_t off,void *dst,size_t n){
 unsigned char *out=dst;
 while(n){
 if(off<offset5||off>=offset5+loaded5){
 offset5=(U)off;loaded5=0;
 int r=check();if(r||!loaded5)return 1;
 }
 U part=loaded5-((U)off-offset5);if(part>n)part=n;
 memcpy(out,range_data+((U)off-offset5),part);out+=part;off+=part;n-=part;
 }
 return 0;
}
#endif
static int remote_movie(char *src){
#ifdef CINE_APP31
 if(!src||strlen(src)>=sizeof file39||!rangeSource39(src))return 13;
 begin39(src);
#endif
 if(!src[0])return 11;
 if(target6(src,1))return 13;media_length=offset5=loaded5=0;
 int r=check();
#ifdef CINE_APP31
 if(!r&&media_length)schedule39();
#endif
 if(!r&&media_length){Media m={0,0,media_length};r=play_media(&m);}
#ifdef CINE_APP31
 trace29("MP4 prefetch hits",aheadHits39);trace29("MP4 cached audio reads",backHits39);
 trace29("MP4 blocking reads",blocking39);trace29("MP4 read wait ms",wait39);
 trace29("MP4 prefetch errors",failed39);planned39=~0u;
#endif
 range_mode=0;return r;
}
