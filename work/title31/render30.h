#include "planes19.h"
static U full30[1080][1920];
static int large30,screen30,resetCanvas31;
static U sourceWidth30,sourceHeight30;
static int convert19(const Planes19 *pic,U w,U h){
 if(!w||!h||w>1920||h>1080||((w|h)&1))return 1;
 sourceWidth30=w;sourceHeight30=h;
 large30=screen30&&quality30==1080&&(w>1280||h>720);
 U width=large30?1920:1280,height=large30?1080:720;
 U dw=width,dh=height;if(w*height>width*h)dh=width*h/w;else dw=height*w/h;
 if(!dh||!dw)return 1;
 static U cols[1920],lastW,lastDW;
 if(lastW!=w||lastDW!=dw){
 for(U i=0;i<dw;i++)cols[i]=i*w/dw;
 lastDW=dw;lastW=w;
 }
 static U oldw,oldh,oldsize;
 if(resetCanvas31||dw!=oldw||dh!=oldh||width!=oldsize){
 if(large30)memset(full30,0,sizeof full30);else memset(frame,0,sizeof frame);
 resetCanvas31=0;oldw=dw;oldh=dh;oldsize=width;
 }
 for(U j=0;j<dh;j++){
 U y=j*h/dh;U yy=j+(height-dh)/2;U *row=(large30?full30[yy]:frame[yy])+(width-dw)/2;
 const unsigned char *lum=pic->data[0]+(int)y*pic->stride[0];
 const unsigned char *ub=pic->data[1]+(int)(y/2)*pic->stride[1];
 const unsigned char *vb=pic->data[2]+(int)(y/2)*pic->stride[2];
 if(w==dw){
 // Adjacent luma samples share one pair of chroma values in YUV420.
 for(U i=0;i<dw;i+=2){
 int u=ub[i/2]-128,v=vb[i/2]-128;
 int red=409*v+128,green=128-100*u-208*v,blue=516*u+128;
 for(U j=0;j<2;j++){
 int l=(lum[i+j]-16)*298;
 row[i+j]=clamp8((l+red)>>8)|(clamp8((l+green)>>8)<<8)|(clamp8((l+blue)>>8)<<16);
 }
 }
 continue;
 }
 for(U i=0;i<dw;i++){
 U x=cols[i];int l=(lum[x]-16)*298+128,u=ub[x/2]-128,v=vb[x/2]-128;
 row[i]=clamp8((l+409*v)>>8)|(clamp8((l-100*u-208*v)>>8)<<8)|(clamp8((l+516*u)>>8)<<16);
 }}
 return 0;
}

static int convert18(const unsigned char *pic,U w,U h){
 if(!pic||!w||!h||w>1920||h>1080)return 1;
 Planes19 p={{pic,pic+w*h,pic+w*h+w*h/4},{(int)w,(int)w/2,(int)w/2}};
 return convert19(&p,w,h);
}
