#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
typedef unsigned U;
#define digits(s) ((U)atoi(s))
static char *find5(char *a,const char *b){char *p=strstr(a,b);return p?p+strlen(b):NULL;}
#define prefix6(a,b) (strncmp(a,b,strlen(b))==0)
#define absolute6(d,s,b) ((void)(b),strcpy(d,s)!=NULL)
#include "seek30.h"
static void bar30(void){}
static char *line6(char **p){
 char *s=*p;while(**p&&**p!='\n')(*p)++;
 if(**p)*(*p)++=0;
 return s;
}
#include "tube8.h"
int main(void){
 assert(quality30==1080);
 char vod[]="#EXTM3U\n#EXTINF:6.2,\na\n#EXTINF:5.02,\nb\n#EXTINF:9.0,\nc\n";
 assert(index30(vod)==3&&total30==20220);
 assert(resumeIndex37(0,3)==0&&resumeIndex37(6199,3)==0);
 assert(resumeIndex37(6200,3)==1&&resumeIndex37(12000,3)==2&&resumeIndex37(total30,3)==0);
 current30=2000;assert(seekIndex30(0,3,1)==2);
 current30=6000;assert(seekIndex30(1,3,1)==2);
 current30=0;assert(seekIndex30(1,3,1)==1);
 current30=11220;assert(seekIndex30(2,3,-1)==0);
 for(quality30=360;quality30<=1080;quality30+=360){
 char master[]="#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=640x360\n360\n#EXT-X-STREAM-INF:RESOLUTION=1920x1080\n1080\n#EXT-X-STREAM-INF:RESOLUTION=1280x720\n720\n";
 assert(variants8(master,"url")==3&&digits(modes8[0].uri)==quality30);
 }
 quality30=1080;
 char rates[]="#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=1920x1080,FRAME-RATE=59.94\n1080\n#EXT-X-STREAM-INF:RESOLUTION=1280x720,FRAME-RATE=60\n720\n";
 assert(variants8(rates,"url")==2&&modes8[0].width==1280&&modes8[0].height==720);
 char film[]="#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=1280x720,FRAME-RATE=60\n720\n#EXT-X-STREAM-INF:RESOLUTION=1920x1080,FRAME-RATE=23.976\n1080\n";
 assert(variants8(film,"url")==2&&modes8[0].width==1920&&modes8[0].height==1080);
 quality30=0;
 char light[]="#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=1280x720\n720\n#EXT-X-STREAM-INF:RESOLUTION=640x360,BANDWIDTH=1200\n1200\n#EXT-X-STREAM-INF:RESOLUTION=640x360,BANDWIDTH=800\n800\n";
 assert(variants8(light,"url")==3&&digits(modes8[0].uri)==800);
 bar30();puts("OK: duration, seek +/-, variant 360/720/1080");return 0;
}
