#include <stdio.h>
#include <string.h>
typedef unsigned U;
static U frame[720][1280],quality30;
static U clamp8(int x){return x<0?0:x>255?255:x;}
#include "render30.h"
extern int open9(void),decode9(unsigned char*,int,Render9,unsigned,int*);
extern void close9(void),lightDecode32(int);
static int render(const Planes19 *pic,U w,U h,U delay,int *n){
 (void)delay;
 if(w!=1920||h!=1080||convert19(pic,w,h)||large30!=(quality30==1080))return 1;
 if(low32!=(quality30==0))return 2;
 if((low32?light32[170][100]:large30?full30[510][300]:frame[340][200])==0)return 1;
 ++*n;return 0;
}
int main(void){
 static unsigned char data[4000000];
 FILE *f=fopen("work/full30.264","rb");if(!f)return 1;
 int size=fread(data,1,sizeof data-64,f);fclose(f);
 if(!convert18(NULL,1920,1080))return 4; screen30=1;
 static unsigned char source[640*360*3/2];
 memset(source,128,sizeof source);quality30=1080;
 if(convert18(source,640,360)||!low32||large30||!light32[10][10])return 7;
 if(convert18(source,640,358)||!low32||light32[0][20])return 8;
 startStats32();for(int j=0;j<12;j++)pace32(j%4==0);
 if(!autoLow32||missed32!=3||shown32!=9)return 5;
 startStats32();if(autoLow32)return 6;
 for(quality30=0;quality30<=1080;quality30+=360){
 if(quality30==360)continue;
 int count=0;if(open9())return 2;
 lightDecode32(quality30==0);
 int r=decode9(data,size,render,41667,&count);
 if(!r)r=decode9(NULL,0,render,41667,&count);
 close9();printf("1080p source to %up: %d frames, result %d\n",quality30?quality30:360,count,r);
 if(r||count!=12)return 3;
 }
 return 0;
}
