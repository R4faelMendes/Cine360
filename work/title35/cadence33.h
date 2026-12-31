// All times in microseconds. No integer 16ms clock and no accumulated rounding.
static inline __attribute__((unused)) uint64_t instant33(uint64_t ticks){return (ticks*1000000u)/60u;}
static inline __attribute__((unused)) unsigned phase33(uint64_t elapsed,unsigned duration){
 if(!duration||elapsed>=duration)return 256;
 return (unsigned)((elapsed*256u+duration/2)/duration);
}
static inline U blend33(U a,U b,U weight){
 U inv=256-weight;
 return ((((a&0xff00ff)*inv+(b&0xff00ff)*weight)>>8)&0xff00ff)|
        ((((a&0xff00)*inv+(b&0xff00)*weight)>>8)&0xff00);
}
// Discontinuous images should change directly. Sample one pixel per small block.
static inline __attribute__((unused)) int cut33(const U *a,const U *b){
 U delta=0;
 for(int y=12;y<360;y+=24)for(int x=16;x<640;x+=32){
  U p=a[y*640+x],q=b[y*640+x];
  int d=(int)((p>>8)&255)-(int)((q>>8)&255);
  delta+=(U)(d<0?-d:d);
 }
 return delta>300u*42u;
}
static void compose33(U *out,const U *a,const U *b,U weight){
 if(!weight||a==b){memcpy(out,a,640u*360*4);return;}
 if(weight==256){memcpy(out,b,640u*360*4);return;}
 if(weight==128){
  for(int i=0;i<640*360;i++)out[i]=(a[i]&b[i])+(((a[i]^b[i])&0xfefefe)>>1);
 }else{
  for(int i=0;i<640*360;i++)out[i]=blend33(a[i],b[i],weight);
 }
}
