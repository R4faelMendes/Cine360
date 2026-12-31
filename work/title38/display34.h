// Native HD path. Decoder buffers stay referenced until the display advances.
// Film frames need one conversion each. The display repeats the front surface
// for the remaining 60 Hz ticks without blending or converting again.
extern void videoVMX34(const Planes19*,unsigned char*,unsigned,unsigned,unsigned,int,unsigned);
// Only two writers, operating on disjoint pairs of rows. Both complete
// their write-combined stores before the new surface is published.
extern int NtCreateSemaphore(U*,const void*,int,int);
extern int NtReleaseSemaphore(U,int,int*);
typedef struct {
 U thread,go,done,attempted,sequence,finished,w,h,top,hd,visible;
 Planes19 bottom;unsigned char *dst;
} Band34;
static Band34 band34;
static U lower34(void *ctx){
 Band34 *b=ctx;U previous=0;
 const int64_t timeout=-10000000;
 for(;;){
  U id=acquire33(&b->sequence);
  if(id==previous){NtWaitForSingleObjectEx(b->go,0,0,&timeout);continue;}
  if(!b->h)return 0;
  videoVMX34(&b->bottom,b->dst,b->w,b->h,b->top,b->hd,b->visible);
  drain28();previous=id;publish33(&b->finished,id);
  NtReleaseSemaphore(b->done,1,NULL);
 }
}
static void closeBand34(void){
 Band34 *b=&band34;
 if(b->thread){
  b->h=0;publish33(&b->sequence,b->sequence+1);
  NtReleaseSemaphore(b->go,1,NULL);
  NtWaitForSingleObjectEx(b->thread,0,0,NULL);NtClose(b->thread);
 }
 if(b->done)NtClose(b->done);
 if(b->go)NtClose(b->go);
 memset(b,0,sizeof *b);
}
static void convertBands34(const Planes19 *p,unsigned char *dst,U w,U h,U top,U visible){
 Band34 *b=&band34;
 if(!b->attempted){
  U id=0;
  if(NtCreateSemaphore(&b->go,NULL,0,1)<0||NtCreateSemaphore(&b->done,NULL,0,1)<0||
    ExCreateThread(&b->thread,256*1024,&id,(void*)startEntry33,(void*)lower34,b,0x10000000)<0){
   b->thread=0;closeBand34();
  }
  b->attempted=1;
 }
 if(!b->thread||h<360){videoVMX34(p,dst,w,h,top,h>576,visible);return;}
 U split=(h/2)&~1u;
 b->w=w;b->h=h-split;b->top=top+split;b->hd=h>576;b->visible=visible;b->dst=dst;b->bottom=*p;
 for(U i=0;i<3;i++)b->bottom.data[i]+=((int)split>>(i?1:0))*p->stride[i];
 U next=b->sequence+1;publish33(&b->sequence,next);
 NtReleaseSemaphore(b->go,1,NULL);
 videoVMX34(p,dst,w,split,top,h>576,visible);
 const int64_t timeout=-10000000;
 while(acquire33(&b->finished)!=next)NtWaitForSingleObjectEx(b->done,0,0,&timeout);
}
static unsigned address34(unsigned x,unsigned y,unsigned pitch){
 unsigned group=((x%32)/8)^((y&8)/4);
 return (y/32)*pitch*32+(y%32)*32+(x/32)*1024+group*16+(x%4)+((x&4)<<1)+((y&1)<<2)-(y&1)*32;
}
static void bands34(VideoPtr28 dst,U pitch,U height,U top,U bottom){
 for(U y=0;y<height;y+=2){
  if(y>=top&&y<bottom)continue;
  VideoPtr28 q=dst+(y/32)*pitch*32+(y%32)*32;
  for(U x=0;x<pitch;x+=32,q+=1024){
   for(U i=0;i<64;i+=4)q[i]=q[i+1]=q[i+2]=q[i+3]=255;
  }
 }
}
static void overlay34(VideoPtr28 dst,U width){
 paint31=width>1280;bar30();
 int x0=scale31(50),x1=scale31(1230),y0=scale31(611),y1=scale31(692);
 int base=scale31(1280),radius=scale31(15);
 int left=(x0*(int)width+base-1)/base,right=x1*(int)width/base;
 int top=(y0*(int)width+base-1)/base,bottom=y1*(int)width/base;
 unsigned short map[1920];
 for(int x=left;x<right;x++)map[x]=(unsigned short)(x*base/width);
 for(int y=top;y<bottom;y++){
  int sy=y*base/width;
  U *p=pixels31(sy);
  for(int x=left;x<right;x++){
   int sx=map[x];
   if((sx<x0+radius||sx>=x1-radius)&&!inside30(sx-x0,sy-y0,x1-x0,y1-y0,radius))continue;
   dst[address34(x,y,width)]=(p[sx]<<8)|255;
  }
 }
 paint31=0;
}
// Irregular dimensions, cropped planes and SD compatibility surfaces.
static void fit34(const Picture33 *pic,U *out,U w,U h){
 U dw=w,dh=h;
 if(pic->width*h>w*pic->height)dh=w*pic->height/pic->width;
 else dw=h*pic->width/pic->height;
 if(!dw||!dh){memset(out,0,w*h*4);return;}
 U left=(w-dw)/2,top=(h-dh)/2;
 unsigned short map[1920];
 for(U i=0;i<dw;i++)map[i]=(unsigned short)(i*pic->width/dw);
 const Planes19 *p=&pic->planes;
 for(U j=0;j<h;j++,out+=w){
  if(j<top||j-top>=dh){memset(out,0,w*4);continue;}
  U y=(j-top)*pic->height/dh;
  const unsigned char *lum=p->data[0]+(int)y*p->stride[0];
  const unsigned char *cb=p->data[1]+(int)(y/2)*p->stride[1];
  const unsigned char *cr=p->data[2]+(int)(y/2)*p->stride[2];
  for(U i=0;i<left;i++)out[i]=0;
  for(U i=0;i<dw;i++){
   U x=map[i];int u=cb[x/2]-128,v=cr[x/2]-128,l=(lum[x]-16)*298+128;
   out[i+left]=clamp8((l+459*v)>>8)|(clamp8((l-55*u-136*v)>>8)<<8)|(clamp8((l+541*u)>>8)<<16);
  }
  for(U i=left+dw;i<w;i++)out[i]=0;
 }
}
// FFmpeg can crop a coded 864-wide frame to e.g. 854. Pad only the
// partial tile, never access the decoder's private padding bytes.
static void displayHD34(const Picture33 *pic,int overlay,int reuse){
 Screen28 *s=&video28;
 U hd=screen30&&(pic->width>1280||pic->height>720);
 U w=hd?1920:1280,h=hd?1080:720;
 U *raw=hd?&full30[0][0]:&frame[0][0];
 const Planes19 *p=&pic->planes;
 uintptr_t mask=0;
 for(U i=0;i<3;i++)mask|=(uintptr_t)p->data[i]|(unsigned)p->stride[i];
 // Keep the encoded width of wide-screen films (e.g. 1728 x 720).
 // The scaler expands one 16:9 surface, including its letterbox bars.
 U padded=(pic->width+31)&~31u,rows=padded/16*9;
 if(s->scalable&&!(mask&15)&&pic->width>=640&&
    padded<=s->outputW&&rows<=s->outputH&&pic->height<=rows){
  w=padded;h=rows;
 }
 surfaceWidth34=w;surfaceHeight34=h;
 if(reuse&&!s->guide){holds34++;return;}
 if(reuse){
  s->back^=1;present31(raw,w,h,1);return;
 }
 if((s->scalable||(s->w==w&&s->h==h))&&padded==w&&pic->height<=h&&!(mask&15)){
  U top=((h-pic->height)/2)&~1u;
  VideoPtr28 dst=s->page[s->back];
  if(pic->height<h)bands34(dst,w,h,top,top+pic->height);
  convertBands34(p,(unsigned char*)dst,w,pic->height,top,pic->width);
  if(overlay)overlay34(dst,w);
  drain28();vmxFrames34++;
  present31(raw,w,h,1);
 }else{
  fit34(pic,raw,w,h);
  if(overlay){paint31=hd;bar30();paint31=0;}
  scaledFrames34++;draw_display(raw,w,h);
 }
}
