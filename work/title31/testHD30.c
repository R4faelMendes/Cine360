#include <stdio.h>
#include <string.h>
typedef unsigned U;
static U frame[720][1280],quality30;
static U clamp8(int x){return x<0?0:x>255?255:x;}
#include "render30.h"
extern int open9(void),decode9(unsigned char*,int,Render9,unsigned,int*);
extern void close9(void);
static int render(const Planes19 *pic,U w,U h,U delay,int *n){
 (void)delay;
 if(w!=1920||h!=1080||convert19(pic,w,h)||large30!=(quality30==1080))return 1;
 if((large30?full30[510][300]:frame[340][200])==0)return 1;
 ++*n;return 0;
}
int main(void){
 static unsigned char data[4000000];
 FILE *f=fopen("work/full30.264","rb");if(!f)return 1;
 int size=fread(data,1,sizeof data-64,f);fclose(f);
 if(!convert18(NULL,1920,1080))return 4; screen30=1;
 for(quality30=720;quality30<=1080;quality30+=360){
 int count=0;if(open9())return 2;
 int r=decode9(data,size,render,41667,&count);
 if(!r)r=decode9(NULL,0,render,41667,&count);
 close9();printf("1080p source to %up: %d frames, result %d\n",quality30,count,r);
 if(r||count!=12)return 3;
 }
 return 0;
}
