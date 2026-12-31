// Direct planar YUV420 -> Xenos 32x32 tiled scanout.
// Integer VMX multiply instructions aren't available on Xenon. Use four
// single-precision lanes with multiply-add and saturating narrowing.
#include <altivec.h>
#include <stdint.h>
#include "planes19.h"
typedef vector unsigned char Bytes;
typedef vector unsigned int Words;
typedef vector signed int Signed;
typedef vector float Floats;
typedef struct {Floats r,g,b;} Add34;
static inline Floats samples34(Bytes v,Bytes mask){
 return vec_ctf((Words)vec_perm((Bytes){0},v,mask),0);
}
static inline Bytes rgb34(Floats y,Floats r,Floats g,Floats b){
 Signed B=vec_cts(vec_add(y,b),0),G=vec_cts(vec_add(y,g),0),R=vec_cts(vec_add(y,r),0);
 Bytes packed=vec_packsu(vec_packs(B,G),vec_packs(R,vec_splats((int)255)));
 return vec_perm(packed,packed,(Bytes){0,4,8,12,1,5,9,13,2,6,10,14,3,7,11,15});
}
static inline void pair34(Bytes a,Bytes b,Bytes u,Bytes v,Bytes mask,Bytes m0,Bytes m1,
                          unsigned char *dst,int hd){
 Floats U=vec_sub(samples34(u,mask),vec_splats(128.f)),V=vec_sub(samples34(v,mask),vec_splats(128.f));
 Floats bias=vec_splats(-18.13f);
 Floats red=vec_madd(V,vec_splats(hd?1.793f:1.596f),bias);
 Floats green=vec_madd(V,vec_splats(hd?-0.533f:-0.813f),vec_madd(U,vec_splats(hd?-0.213f:-0.392f),bias));
 Floats blue=vec_madd(U,vec_splats(hd?2.112f:2.017f),bias);
 Floats scale=vec_splats(1.16438f);
 Floats r=vec_mergeh(red,red),g=vec_mergeh(green,green),bl=vec_mergeh(blue,blue);
 vec_st(rgb34(vec_madd(samples34(a,m0),scale,(Floats){0}),r,g,bl),0,dst);
 vec_st(rgb34(vec_madd(samples34(b,m0),scale,(Floats){0}),r,g,bl),16,dst);
 r=vec_mergel(red,red);g=vec_mergel(green,green);bl=vec_mergel(blue,blue);
 vec_st(rgb34(vec_madd(samples34(a,m1),scale,(Floats){0}),r,g,bl),32,dst);
 vec_st(rgb34(vec_madd(samples34(b,m1),scale,(Floats){0}),r,g,bl),48,dst);
}
#define PICK(n) (Bytes){0,0,0,16+n,0,0,0,17+n,0,0,0,18+n,0,0,0,19+n}
// Caller checks aligned base and strides, width multiple of 32 and even height.
void videoVMX34(const Planes19 *p,unsigned char *dst,unsigned w,unsigned h,unsigned top,int hd,unsigned visible){
 for(unsigned j=0;j<h;j+=2){
  const unsigned char *a=p->data[0]+(int)j*p->stride[0],*b=a+p->stride[0];
  const unsigned char *u=p->data[1]+(int)(j>>1)*p->stride[1],*v=p->data[2]+(int)(j>>1)*p->stride[2];
  unsigned y=j+top,shift=(y&8)>>2;
  unsigned char *d=dst+((y/32)*w*32+(y%32)*32)*4;
  for(unsigned i=0;i<w;i+=32,d+=4096){
   const unsigned char *aa=a+i,*bb=b+i,*uu=u+i/2,*vv=v+i/2;
   unsigned char edge[96] __attribute__((aligned(16)));
   if(i+32>visible){
    unsigned n=visible-i;
    for(unsigned k=0;k<32;k++){
     edge[k]=k<n?aa[k]:16;edge[k+32]=k<n?bb[k]:16;
    }
    for(unsigned k=0;k<16;k++){
     edge[k+64]=2*k<n?uu[k]:128;edge[k+80]=2*k<n?vv[k]:128;
    }
    aa=edge;bb=edge+32;uu=edge+64;vv=edge+80;
   }
   Bytes U=vec_ld(0,uu),V=vec_ld(0,vv);
   Bytes A=vec_ld(0,aa),B=vec_ld(0,bb);
   pair34(A,B,U,V,PICK(0),PICK(0),PICK(4),d+(0^shift)*64,hd);
   pair34(A,B,U,V,PICK(4),PICK(8),PICK(12),d+(1^shift)*64,hd);
   A=vec_ld(16,aa);B=vec_ld(16,bb);
   pair34(A,B,U,V,PICK(8),PICK(0),PICK(4),d+(2^shift)*64,hd);
   pair34(A,B,U,V,PICK(12),PICK(8),PICK(12),d+(3^shift)*64,hd);
  }
 }
}
