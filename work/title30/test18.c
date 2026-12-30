#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
typedef unsigned U;
static U frame[360][640],old[360][640],a[1920*1080],b[1920*1080];
static unsigned char pic[1280*720*3/2];
static U clamp8(int v){return v<0?0:v>255?255:v;}
#include "scale18.h"
static void before(U w,U h){
 U dw=640,dh=360;if(w*360>640*h)dh=640*h/w;else dw=360*w/h;
 if(!dh||!dw)return;
 for(U j=0;j<dh;j++){
 U y=j*h/dh;U *row=old[j+(360-dh)/2]+(640-dw)/2;
 for(U i=0;i<dw;i++){
 U x=i*w/dw,c=w*h+(y/2)*(w/2)+x/2;
 int l=(pic[y*w+x]-16)*298+128,u=pic[c]-128,v=pic[c+w*h/4]-128;
 row[i]=clamp8((l+409*v)>>8)|(clamp8((l-100*u-208*v)>>8)<<8)|(clamp8((l+516*u)>>8)<<16);
 }}

}
static void oldscale(U sw,U sh){
 for(U j=0;j<sh;j++){U *src=old[j*360/sh],*dst=a+j*sw;
 for(U x=0;x<sw;x++)dst[x]=src[x*640/sw];}
}
int main(void){
 U dims[][4]={{1280,720,1280,720},{1280,536,1920,1080},{864,360,1280,720},{848,480,1920,1080},{640,360,720,480},{320,240,1360,768},{720,576,640,480}};
 for(size_t i=0;i<sizeof pic;i++)pic[i]=(unsigned char)rand();
 for(int i=0;i<7;i++){
 U *d=dims[i];before(d[0],d[1]);oldscale(d[2],d[3]);
 if(convert18(pic,d[0],d[1]))return 1;
 scale18(b,d[2],d[3]);
 if(memcmp(frame,old,sizeof frame)||memcmp(a,b,d[2]*d[3]*4))return 2;
 }
 puts("7/7 identical");
 volatile U checksum=0;clock_t t=clock();
 for(U i=0;i<80;i++){pic[i]++;before(1280,720);oldscale(1280,720);checksum+=a[130000+i];}
 clock_t m=clock();
 for(U i=0;i<80;i++){pic[i]++;convert18(pic,1280,720);scale18(b,1280,720);checksum+=b[130000+i];}
 printf("80 frames 720p PC old=%ld new=%ld ticks checksum=%u\n",(long)(m-t),(long)(clock()-m),checksum);
 return 0;
}
