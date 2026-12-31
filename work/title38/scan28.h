// Cine360 0.28. Display conventions from the XSDK hardware probes and Xenon Forge.
// See Licencas/XSDK-MIT.txt and Licencas/Xenon-Forge-MIT.txt. No change of TV mode.
// All addresses below are word indices in the Xbox 360 GPU register window.
#include <stdint.h>
#include <stddef.h>
#include <string.h>
typedef uint32_t Word28;
typedef volatile Word28 *VideoPtr28;
#ifndef SIM28
static VideoPtr28 const regs28=(VideoPtr28)0x7fc80000u;
static void drain28(void){__asm__ volatile("sync" ::: "memory");}
extern void *MmAllocatePhysicalMemoryEx(unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern unsigned MmGetPhysicalAddress(const void *);
extern void MmFreePhysicalMemory(unsigned,void *);
extern unsigned VdInitializeEngines(unsigned,void (*)(void *),void *,const unsigned *,const unsigned *);
extern void VdShutdownEngines(void);
extern void VdInitializeRingBuffer(unsigned,unsigned);
extern void VdEnableRingBufferRPtrWriteBack(unsigned,unsigned);
extern void VdSetSystemCommandBufferGpuIdentifierAddress(VideoPtr28);
extern void VdGetSystemCommandBuffer(void *,unsigned *);
extern void VdSwap(VideoPtr28,const unsigned *,VideoPtr28,void *,unsigned,unsigned *,unsigned *,unsigned *,unsigned *,unsigned *);
#endif
enum {
 MIRROR28=0xa10, STRIDE28=0xa11, LATCH28=0x183b, FRONT28=0x1844,
 PITCH28=0x1848, RIGHT28=0x184d, BOTTOM28=0x184e, VIEW28=0x1961,
 RAMP_MODE28=0x1921, RAMP_INDEX28=0x1922, CHANNELS28=0x1927,
 AUTOFILL28=0x1928, LUT28=0x1930, WPTR28=0x1c5, RING28=8192
};
typedef struct {
 unsigned address,pitch,right,bottom,mirror,stride;
} Surface28;
typedef struct {
 Surface28 original;
 unsigned w,h,pitch,physical[2],back,frames;
 VideoPtr28 page[2],commands,report;
 unsigned ringPos,owned,attached,active,changed,guide,lutReady;
 unsigned short xmap[1920],xhd[1920],xlow[1920];
 unsigned originalScale[10],outputW,outputH,scalable,resized;
} Screen28;
static Screen28 video28;
static int direct28;
// XSDK display.c, MIT. Only change the viewport, never retime the TV.
typedef struct {
 unsigned width,height,interlaced,wide,hd;
 float rate;
 unsigned standard,reserved[5];
} Mode32;
#ifdef SIM28
static Mode32 simulated32;
static void VdQueryVideoMode(Mode32 *m){*m=simulated32;}
#else
extern void VdQueryVideoMode(Mode32 *);
#endif
static const unsigned scaler32[]={0x1964,0x1965,VIEW28,0x197a,0x196c,0x196d,0x196e,0x1970,0x1971,0x1972};
static void setScale32(const unsigned *v){
 regs28[0x1973]=0x10000;drain28();
 for(unsigned i=0;i<10;i++)regs28[scaler32[i]]=v[i];
 drain28();regs28[0x1973]=0;drain28();
}
static void resize32(Screen28 *s){
 unsigned x=(unsigned)(((uint64_t)s->w<<24)/s->outputW);
 unsigned y=(unsigned)(((uint64_t)s->h<<24)/s->outputH);
 unsigned v[]={x!=0x1000000||y!=0x1000000,0x101,s->w<<16|s->h,s->w/4-1,
  s->originalScale[4]|256,x,0x18000+(x>>9),s->originalScale[7]|256,y,0x18000+(y>>9)};
 setScale32(v);s->resized=1;
}
static void stopped28(void *ctx){(void)ctx;}
static void release28(VideoPtr28 ptr){
 if(ptr)MmFreePhysicalMemory(0,(void*)ptr);
}
static VideoPtr28 allocate28(unsigned bytes,unsigned cachedFlags,unsigned *address){
 // 64 KiB pages, read/write title memory, physically visible to Xenos.
 bytes=(bytes+65535u)&~65535u;
 void *ptr=MmAllocatePhysicalMemoryEx(0,bytes,0x20000004u|cachedFlags,0,0x1fffffffu,65536);
 if(!ptr)return NULL;
 *address=MmGetPhysicalAddress(ptr);
 if(!*address||(*address&4095)||*address>0x20000000u-bytes){
  MmFreePhysicalMemory(0,ptr);return NULL;
 }
 return ptr;
}
static int colors28(void){
 regs28[LUT28]=0;regs28[RAMP_INDEX28]=0;regs28[RAMP_MODE28]=0;
 regs28[CHANNELS28]=7;regs28[AUTOFILL28]=1;drain28();
 for(unsigned i=0;i<100;i++){
  if(regs28[AUTOFILL28]&2)return 1;
  pause_ms(1);
 }
 return (regs28[AUTOFILL28]&2)!=0;
}
static int apply28(Surface28 s,int full){
 regs28[MIRROR28]=s.mirror;
 if(full)regs28[STRIDE28]=s.stride;
 regs28[FRONT28]=s.address;
 if(full){regs28[PITCH28]=s.pitch;regs28[RIGHT28]=s.right;regs28[BOTTOM28]=s.bottom;}
 drain28();regs28[LATCH28]=1;drain28();
 // Hardware clears this bit at latch. The emulator can leave it set.
 if(video28.lutReady)for(unsigned i=0;i<1000&&regs28[LATCH28];i++){}
 if(full&&video28.lutReady)for(unsigned i=0;i<50&&regs28[LATCH28];i++)pause_ms(1);
 int ok=!regs28[LATCH28];regs28[LATCH28]=0;drain28();
 return ok;
}
static void attach28(Screen28 *s){
 unsigned base=0,report=0;
 s->commands=allocate28(RING28*4,0x400,&base);
 s->report=allocate28(4096,0x200,&report);
 if(!s->commands||!s->report){log6("32 Sem memoria para Guia, modo direto\r\n");return;}
 for(unsigned i=0;i<1024;i++)s->report[i]=0;
 drain28();
 VdInitializeRingBuffer(base,12);
 VdEnableRingBufferRPtrWriteBack(report+60,6);
 VdSetSystemCommandBufferGpuIdentifierAddress(s->report+2);
 s->attached=s->active=1;
 // One ME_INIT, then register 0x0d02 as in Xenon Forge. Pad to exactly
 // 64 words. Each subsequent VdSwap occupies one whole 64-word slot.
 VideoPtr28 q=s->commands;
 for(unsigned i=0;i<64;i++)q[i]=0;
 q[0]=0xc0114800;q[1]=0x3ff;
 for(unsigned i=0;i<8;i++)q[i+4]=i*128;
 q[12]=0x10800;q[13]=7;q[19]=0x0d02;q[20]=0x10800;
 q[21]=0xc0291000; // NOP with 42 payload words
 s->ringPos=64;drain28();regs28[WPTR28]=s->ringPos;
 log6("33 Fila do Guia iniciada\r\n");
}
static int queue28(Screen28 *s,Surface28 *shown){
 unsigned freeWords=(s->report[15]-s->ringPos-1)&(RING28-1);
 if(freeWords<64){
  // Never overwrite unread packets or abort the title on a stalled ring.
  for(unsigned i=0;i<40&&freeWords<64;i++){
   pause_ms(1);freeWords=(s->report[15]-s->ringPos-1)&(RING28-1);
  }
  if(freeWords<64){s->active=0;log6("34 Fila parada, mantendo modo direto\r\n");return 0;}
 }
 unsigned base=(unsigned)(uintptr_t)s->page[s->back];
 unsigned fetch[6]={0x80000002u|((s->pitch/32)<<22),base|0x86u,
  ((s->h-1)<<13)|(s->w-1),0,0,512};
 unsigned sys[37]={0},id=0,ptr=base,format=6,space=0,w=s->w,h=s->h;
 VdGetSystemCommandBuffer(sys,&id);
 VdSwap(s->commands+s->ringPos,fetch,s->report+2,sys,id,&ptr,&format,&space,&w,&h);
 s->ringPos=(s->ringPos+64)&(RING28-1);
 drain28();regs28[WPTR28]=s->ringPos;
 if(!sys[0]||!sys[1])return 0;
 // An active Guide may use a different surface. Never read XAM pixels.
 for(unsigned i=0;i<4000&&s->report[2]!=id;i++)pause_ms(1);
 if(s->report[2]!=id){s->active=0;log6("35 Guia sem resposta, modo direto\r\n");return 0;}
 if(!ptr||ptr==base||format!=6||space||w<s->w||w>1920||h!=s->h)return 0;
 unsigned phys=MmGetPhysicalAddress((void *)(uintptr_t)ptr),pitch=(w+31)&~31u;
 if(!phys||(phys&4095)||phys>0x20000000u-pitch*((h+31)&~31u)*4)return 0;
 *shown=(Surface28){phys,pitch,pitch,h,phys,pitch};
 return 1;
}
void close_display(void){
 Screen28 *s=&video28;
 if(s->owned){
  if(s->changed){
   if(s->resized)setScale32(s->originalScale);
   if(!apply28(s->original,1))log6("81 Sem confirmacao de retorno da tela\r\n");
   pause_ms(40);
  }
  if(s->attached){
   for(unsigned i=0;i<100&&s->report[15]!=s->ringPos;i++)pause_ms(1);
   VdSetSystemCommandBufferGpuIdentifierAddress(NULL);
   regs28[0x0d02]=0x800;drain28();
  }
  log6("82 Devolvendo video ao sistema\r\n");
  VdShutdownEngines();
  log6("83 Video devolvido\r\n");
 }
 release28(s->commands);release28(s->report);release28(s->page[0]);release28(s->page[1]);
 memset(s,0,sizeof *s);
}
int start_display(void){
 Screen28 *s=&video28;
 if(s->owned)return -1;
 if(!VdInitializeEngines(0x4f810000,stopped28,NULL,NULL,NULL))return -2;
 s->owned=1;log6("20 GPU adquirida\r\n");
 s->original=(Surface28){regs28[FRONT28],regs28[PITCH28],regs28[RIGHT28],
   regs28[BOTTOM28],regs28[MIRROR28],regs28[STRIDE28]};
 unsigned size=regs28[VIEW28];
 s->w=size>>16;s->h=size&65535u;
 if(s->w<320||s->h<200||s->w>1920||s->h>1080){close_display();return -3;}
 Mode32 mode={0};
 if(!direct28)VdQueryVideoMode(&mode);
#ifdef CINE_HD_CHECK
 // Diagnostic only: exercise full-size buffers even when Xenia starts at 720p.
 mode=(Mode32){.width=1920,.height=1080,.wide=1};
#endif
 s->scalable=mode.wide&&!mode.interlaced&&mode.width>=s->w&&mode.height>=s->h&&
   ((mode.width==1920&&mode.height==1080)||(mode.width==1280&&mode.height==720));
 if(s->scalable){
  for(unsigned i=0;i<10;i++)s->originalScale[i]=regs28[scaler32[i]];
  s->w=s->outputW=mode.width;s->h=s->outputH=mode.height;
  log6("22 Saida progressiva, escala Xenos\r\n");
 }
 retry32:
 s->pitch=(s->w+31u)&~31u;
 unsigned bytes=s->pitch*((s->h+31u)&~31u)*4;
 for(unsigned i=0;i<2;i++){
  if(!s->page[i])s->page[i]=allocate28(bytes,0x400,&s->physical[i]);
  if(!s->page[i]){
   if(!s->scalable||size==(s->w<<16|s->h)){close_display();return -4;}
   // Retain any larger first allocation until shutdown.
   s->scalable=0;s->w=size>>16;s->h=size&65535u;goto retry32;
  }
 }
 for(unsigned x=0;x<s->w;x++){s->xlow[x]=(unsigned short)(x*640/s->w);s->xmap[x]=(unsigned short)(x*1280/s->w);s->xhd[x]=(unsigned short)(x*1920/s->w);}
 int ok=colors28();s->lutReady=(unsigned)ok;
 log6(ok?"21 LUT pronta\r\n":"21 LUT sem confirmacao\r\n");
 if(direct28)log6("31 Modo direto sem Guia\r\n");
 else attach28(s);
 return (int)(s->w<<16|s->h);
}
// Pairs of lines in 32x32 tiles, grouped into 16 consecutive words. Volatile
// aligned 32-bit stores prevent compiler merging on write-combined pages.
static inline unsigned mean32(unsigned a,unsigned b){
 return (a&b)+(((a^b)&0xfefefe)>>1);
}
static void tile28(Screen28 *s,VideoPtr28 dst,const unsigned *src,unsigned width,unsigned height){
 for(unsigned y=0;y<((s->h+31u)&~31u);y+=2){
  unsigned upper=y*height/s->h,lower=(y+1)*height/s->h;
  unsigned row=(y/32)*s->pitch*32+(y%32)*32;
  for(unsigned x=0;x<s->pitch;x+=8){
   unsigned group=((x%32)/8)^((y&8)/4);
   VideoPtr28 slot=dst+row+(x/32)*1024+group*16;
   if(width==s->w&&height==s->h&&x+8<=width&&y+1<height){
    const unsigned *a=src+y*width+x,*b=a+width;
    for(unsigned j=0;j<2;j++){
     for(unsigned k=0;k<4;k++)slot[k]=(a[k]<<8)|255;
     for(unsigned k=0;k<4;k++)slot[k+4]=(b[k]<<8)|255;
     slot+=8;a+=4;b+=4;
    }
    continue;
   }
   if(!direct28&&width==1920&&s->w==1280&&s->h==720&&y<720){
    // The two destination rows cover three HD rows. Reuse their centre.
    const unsigned *a=src+upper*1920+x*3/2;
    for(unsigned i=0;i<8;i+=2,a+=3){
     unsigned off=i%4+(i/4)*8;
     for(unsigned j=0;j<2;j++){
      unsigned u=mean32(a[j],a[j+1]),c=mean32(a[1920+j],a[1921+j]),l=mean32(a[3840+j],a[3841+j]);
      slot[off+j]=(mean32(u,mean32(u,c))<<8)|255;
      slot[off+j+4]=(mean32(l,mean32(l,c))<<8)|255;
     }
    }
    continue;
   }
   for(unsigned k=0;k<8;k++){
    unsigned off=k%4+(k/4)*8,u=0,l=0;
    if(x+k<s->w&&upper<height){
     unsigned col=width==1920?s->xhd[x+k]:width==640?s->xlow[x+k]:s->xmap[x+k];
     u=src[upper*width+col];
     if(lower<height)l=src[lower*width+col];
    }
    slot[off]=(u<<8)|255u;
    slot[off+4]=(l<<8)|255u;
   }
  }
 }
 drain28();
}
#ifndef CINE_APP31
typedef unsigned U;
#include "cadence33.h"
#endif
static unsigned *second33;
static unsigned weight33;
static void tileBlend33(VideoPtr28 dst,const unsigned *left,const unsigned *right,unsigned weight){
 for(unsigned y=0;y<360;y+=2){
  unsigned row=(y/32)*640*32+(y%32)*32;
  for(unsigned x=0;x<640;x+=8){
   unsigned group=((x%32)/8)^((y&8)/4);
   VideoPtr28 slot=dst+row+(x/32)*1024+group*16;
   for(unsigned i=0;i<8;i+=4){
    unsigned off=y*640+x+i;
    for(unsigned k=0;k<4;k++)slot[k]=(blend33(left[off+k],right[off+k],weight)<<8)|255;
    off+=640;
    for(unsigned k=0;k<4;k++)slot[k+4]=(blend33(left[off+k],right[off+k],weight)<<8)|255;
    slot+=8;
   }
  }
 }
 // Only 360 of the 384 allocated lines are scanned out.
 drain28();
}
static void present31(unsigned *src,unsigned w,unsigned h,int reuse){
 Screen28 *s=&video28;
 if(!s->owned||!src)return;
 int native=reuse&&s->scalable&&w>=640&&w<=s->outputW&&!(w%32)&&h==w/16*9&&h<=s->outputH;
 if(!native&&(w!=1280||h!=720)&&!(w==1920&&h==1080)&&!(w==640&&h==360))return;
 // Reserve two HD pages once. On a smaller frame let Xenos upscale, not the CPU.
 int resized=0;
 if(s->scalable){
  unsigned width=w>s->outputW?s->outputW:w,height=h>s->outputH?s->outputH:h;
  resized=!s->frames||width!=s->w||height!=s->h;
  s->w=width;s->h=height;s->pitch=(width+31)&~31u;
 }
 unsigned addr=s->physical[s->back];
 Surface28 view={addr,s->pitch,s->pitch,s->h,addr,s->pitch};
 if(!reuse){
  if(second33&&w==640&&s->w==640&&s->h==360)tileBlend33(s->page[s->back],src,second33,weight33);
  else tile28(s,s->page[s->back],src,w,h);
 }
 // Publish the first frame before issuing any system overlay work.
 int guide=0;
 if(s->frames&&s->active)guide=queue28(s,&view);
 if(resized)resize32(s);
 int latched=apply28(view,resized||!s->frames||s->guide!=(unsigned)guide);
 if(!s->frames){
  log6(latched?"24 Tela aplicada\r\n":"24 Tela sem confirmacao\r\n");
  log6(regs28[FRONT28]==addr?"25 Endereco confirmado\r\n":"25 Endereco divergente\r\n");
 }
 if((unsigned)guide!=s->guide)log6(guide?"36 Guia ativo\r\n":"37 Tela do app\r\n");
 s->changed=1;s->guide=(unsigned)guide;s->frames++;s->back^=1;
}

void draw_display(unsigned *src,unsigned w,unsigned h){present31(src,w,h,0);}
#ifndef CINE_APP31
static unsigned canvas33[360][640];
#endif
static __attribute__((unused)) void compositeDisplay33(unsigned *a,unsigned *b,unsigned mix){
 if(!mix){draw_display(a,640,360);return;}
 if(video28.scalable){
  second33=b;weight33=mix;draw_display(a,640,360);second33=NULL;
 }else{
  compose33(&canvas33[0][0],a,b,mix);
  draw_display(&canvas33[0][0],640,360);
 }
}
#if defined(CINE_APP31) && !defined(SIM28)
static void repeat31(void){
 // Keep Guide composition alive without writing either surface again.
 if(!video28.active||!video28.frames)return;
 video28.back^=1;
 present31(&full30[0][0],1920,1080,1);
}
#endif
#ifdef CINE_APP31
#include "display34.h"
#endif
