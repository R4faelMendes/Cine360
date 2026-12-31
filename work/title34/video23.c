#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned U;
static U frame[360][640];
static U clamp8(int v){return v<0?0:v>255?255:v;}
#include "scale18.h"
extern int open9(void),decode9(unsigned char*,int,Render9,unsigned,int*);
extern void close9(void);
static U canvas[720*1280],baseline[360][640];
static unsigned char packed[1280*720*3/2],data[1000000];
static int render(const Planes19 *p,U w,U h,U delay,int *count){
 (void)delay;if(w!=1280||h!=720)return 1;U off=0;
 for(int i=0;i<3;i++)for(U j=0;j<(i?h/2:h);j++){
 U n=i?w/2:w;memcpy(packed+off,p->data[i]+(int)j*p->stride[i],n);off+=n;
 }
 if(convert18(packed,w,h))return 1;
 memcpy(baseline,frame,sizeof frame);memset(frame,0,sizeof frame);
 if(convert19(p,w,h)||memcmp(frame,baseline,sizeof frame))return 1;
 scale18(canvas,1280,720);
 static unsigned char reference[12][640*360*4];static int total;
 if(*count>=12)return 1;
 if(total<12)memcpy(reference[*count],frame,sizeof frame);
 else if(memcmp(reference[*count],frame,sizeof frame))return 1;
 total++;++*count;return 0;
}
extern int segment_start22(void);
int main(void){
 FILE*f=fopen("work/test21.264","rb");if(!f)return 1;
 int size=(int)fread(data,1,sizeof(data)-64,f);fclose(f);
 for(int i=0;i<20;i++){
 int n=0;if(i<10?open9():segment_start22())return 2;
 int r=decode9(data,size,render,41667,&n);
 if(!r)r=decode9(NULL,0,render,41667,&n);
 if(i<10||i==19)close9();if(r||n!=12)return 3;
 }
 extern unsigned allocated23,reused23;
 printf("allocated=%u reused=%u\n",allocated23,reused23);
 puts("240 frames: 10 cold starts and 10 sequential segments");
 return 0;
}


