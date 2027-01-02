#include "timeline.h"
#include "timing20.h"
#include "log12.h"
#define WEBTEST "https://devstreaming-cdn.apple.com/videos/streaming/examples/bipbop_4x3/gear1/prog_index.m3u8"
static int load6(const char *url,int mode){
 http12=0;int r=target6(url,mode);if(r)return r;
 r=check();event12("HTTP GET",r);if(r&&http12>=300&&http12<=599)return 18;return r;
}
static unsigned char aud6[1048576+64];
static unsigned size6,at6,ms6;
static NeAACDecHandle ad6;
static Rate35 rate6;
static int setup_audio6(void){
 rate6=(Rate35){0};
 if(size6<7){audioErrors35++;return 0;}
 ad6=NeAACDecOpen();if(!ad6){audioErrors35++;return 0;}
 unsigned long rate=0;unsigned char ch=0;
 long skip=NeAACDecInit(ad6,aud6,size6,&rate,&ch);
 if(skip<0||(unsigned long)skip>=size6||rate<8000||rate>96000||ch<1||ch>8){
 audioErrors35++;NeAACDecClose(ad6);ad6=NULL;return 0;}
 at6=skip;return 1;
}
static void play_audio6(unsigned index,unsigned delay){
 if(!ad6)return;

 U target=(U)(((uint64_t)delay*index)*48/1000);
 if(index<=nclock6&&index)target=(U)(((uint64_t)(time6[index-1]-time6[0])*8)/15)+delay*48/1000;
 for(int rounds=0;rounds<6&&ms6<target&&at6+7<=size6;rounds++){
 NeAACDecFrameInfo f={0};short *samples=NeAACDecDecode(ad6,&f,aud6+at6,size6-at6);
 if(!f.bytesconsumed||f.bytesconsumed>size6-at6){audioErrors35++;at6=size6;break;}
 if(f.error){audioErrors35++;at6+=f.bytesconsumed;continue;}
 at6+=f.bytesconsumed;
 ms6+=output35(&rate6,&f,samples);
 }
}
static uint64_t pts6(unsigned char *p){return ((uint64_t)(p[0]&14)<<29)|((U)p[1]<<22)|((U)(p[2]&254)<<14)|((U)p[3]<<7)|(p[4]>>1);}
#ifdef CINE_APP31
static int fast36,warming37;
static int primeFrame37(const Planes19 *p,U w,U h,U delay,int *count){
 (void)p;(void)w;(void)h;(void)delay;
 ++*count;return 1;
}
#endif
static int segment6(void){
 int pid=-1,aud=-1,frames6=0;U out=0,delay=40000;int seen=0;
 if(len6%188)return 8;
#ifdef PT38_ONLY
 aud=audioPid38(block6,len6);if(aud==-2)return 38;
#endif
 size6=at6=ms6=0;
 for(U off=0;off<len6;off+=188){
 unsigned char *p=block6+off;if(p[0]!=0x47||p[1]&128||p[3]&192)return 8;
 if(!(p[3]&16))continue;
 int id=((p[1]&31)<<8)|p[2];U k=4;if(p[3]&32)k+=1+p[4];if(k>=188)continue;
 if(p[1]&64){
 if(k+9>188||p[k]||p[k+1]||p[k+2]!=1)continue;
 if((p[k+3]&240)==224&&pid<0)pid=id;
 if((p[k+3]&224)==192&&aud<0)aud=id;
 if(id==pid&&k+14<=188&&(p[k+7]&128)&&p[k+8]>=5){
 uint64_t pts=pts6(p+k+9);
 if(seen<2048){positions6[seen]=out;time6[seen]=pts;}

 seen++;}
 k+=9+p[k+8];}
 if(k>=188)continue;
 if(id==pid){memmove(block6+out,p+k,188-k);out+=188-k;}
 if(id==aud&&size6+188-k<=sizeof aud6-64){memcpy(aud6+size6,p+k,188-k);size6+=188-k;}
 }
 nclock6=0;if(!out||segment_start22())return 8;
 memset(aud6+size6,0,64);memset(block6+out,0,64);
#ifdef CINE_APP31
 lightDecode32(fast36?2:1);
 if(warming37){
  // Populate H.264 parameter sets without displaying the opening scene
  // or feeding any of its audio to the output ring.
  int rc=decode9(block6,out,primeFrame37,delay,&frames6);
  if(!rc)rc=decode9(NULL,0,primeFrame37,delay,&frames6);
  return rc==7&&frames6?0:8;
 }
#endif
 delay=cadence20((U)seen,delay);setup_audio6();
#ifdef CINE_APP31
 if(checkSound35){
  // Validate actual decoded samples, not silence level. A quiet intro is valid.
  checkSound35=0;
  if(ad6)play_audio6(1,delay);
  trace29("AAC first samples",ms6);
  if(!ms6){
   if(ad6){NeAACDecClose(ad6);ad6=NULL;}
   nclock6=0;return 26;
  }
 }
#endif
#ifndef CINE_APP31
 nextframe=now();
#endif
 int r=decode9(block6,out,render9,delay,&frames6);
 if(!r)r=decode9(NULL,0,render9,delay,&frames6);
 if(ad6){NeAACDecClose(ad6);ad6=NULL;}
 nclock6=0;return r?r:frames6?0:8;
}
static char list6[524288];
static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}
#include "tube8.h"
#ifdef CINE_APP31
#include "ahead36.h"
#endif
// Retry transient failures before abandoning a rendition.
static int fetch27(const char *uri){
#if defined(CINE_APP31) && !defined(CINE_STREAM_CHECK)
 if(!segment38(uri))return 13;
#endif
 for(int attempt=0;;attempt++){
 int r=load6(uri,2);
 if(!r||attempt==2)return r;
 if(!(r==7||r==8||(r==14&&(http12==0||http12==200))||
 (r==18&&(http12==408||http12==502||http12==503||http12==504))))return r;
 for(int i=0;i<(attempt?8:2);i++){if(keys()&0x2000)return -1;pause_ms(50);}
 }
}
static int hls6(const char *link,int maxseg){
 char base[512],next[512];add(base,link);
 int r=0,found=0;
 int options=0,choice=0,cancelled=0;
retry8:
 r=fetch27(base);if(r==-1)return 0;event12("HLS playlist",r);
 if(!r&&len6<sizeof list6&&prefix6((char*)block6,"#EXTM3U")){
#ifdef PT38_ONLY
 if(!hlsLanguage38((char*)block6))return 38;
#endif
 memcpy(list6,block6,len6+1);
 if(!options&&find5(list6,"#EXT-X-STREAM-INF:")){options=variants8(list6,base);if(!options)return 14;goto next8;}
 if(!find5(list6,"#EXT-X-ENDLIST")||find5(list6,"#EXT-X-KEY")||find5(list6,"#EXT-X-MAP")||find5(list6,"#EXT-X-BYTERANGE"))r=14;
 }else if(!r)r=14;
 if(r)goto next8;
#ifdef CINE_APP31
 buffering33=1;adoptHls33=1;seekAt35=0;seekLatency35=0;clearRecent35();
#endif
 played=queued=paused=0;previous=keys();void *h=NULL;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);
 char *cur=list6;
#ifdef CINE_HD
 int pos30=0,n30=index30(cur);
 if(!n30){r=14;goto finish30;}
#ifdef CINE_APP31
 int triedInit37=0;
 resetAhead36(base,n30,choice-1,maxseg?0:options);
 if(resumeMs37)pos30=resumeIndex37(resumeMs37,n30);
#ifdef CINE_STREAM_CHECK
 trace29("Initial segment",pos30);
#endif
#endif
 jump30=0;overlay30=now()+3000000;
 while(pos30<n30&&(!maxseg||found<maxseg)){
 char *l=segments30[pos30];current30=starts30[pos30];
#else
 while(*cur&&(!maxseg||found<maxseg)){
 char *l=line6(&cur);if(!*l||*l=='#')continue;
#endif
 if(keys()&0x2000){cancelled=1;break;}
#ifdef CINE_APP31
 if(readyToSwitch36(pos30)){commit36();l=segments30[pos30];}
#endif
 if(!absolute6(next,l,base)){r=14;break;}
#ifdef CINE_APP31
#ifndef CINE_STREAM_CHECK
 if(!segment38(next)){r=13;break;}
#endif
 Pressure36 before=pressure36();
 uint64_t netStart32=now();
 int fromCache=restore35(pos30);
 speed37=0;
 if(!fromCache)publish33(&fetching37,1);
 int ahead=fromCache?2:readAhead31(next);
 if(!ahead&&!commandPending37()){
  miss31++;r=fetch27(next);trackGet37((U)((now()-netStart32)/1000));
 }else r=0;
 publish33(&fetching37,0);
 if(commandPending37()){
  stopMovie33(0);
  if(!jump30){cancelled=1;break;}
  pos30=seekIndex30(pos30,n30,jump30);jump30=0;queued=played;r=0;
  continue;
 }
 if(ahead<0){cancelled=1;break;}
 netWait32+=(U)((now()-netStart32)/1000);
 if(!r){
  if(fromCache)hits36++;
#ifdef CINE_STREAM_CHECK
  if(!movieThread33&&seekAt35){trace29("Seek cache or prefetch",ahead);trace29("Seek wait ms",(U)((now()-netStart32)/1000));}
#endif
  playing36=pos30;
  end36=maxseg&&found+1>=maxseg?pos30+1:n30;
  pump36();
  if(!fromCache)retain35(pos30);
 }
#else
 r=fetch27(next);
#endif
 if(r==-1){cancelled=1;break;}
 if(r)break;
#ifdef CINE_APP31
 uint64_t decodeStart32=now();
 int resume36=!movieThread33&&!!seekAt35;
 checkSound35=!found&&!movieThread33&&!resume36;
#endif
 r=segment6();
#ifdef CINE_APP31
 if(r==8&&resumeMs37&&pos30>0&&!found&&!movieThread33&&!triedInit37){
  // A cold start can lack SPS/PPS, even though a normal seek worked.
  // Retry exactly once, retaining the target TS and the same rendition.
  triedInit37=1;close9();queued=played;checkSound35=0;
  if(keys()&0x2000){cancelled=1;break;}
  if(!absolute6(next,segments30[0],base)){r=14;break;}
  r=fetch27(next);
  if(r==-1){cancelled=1;break;}
  if(!r){warming37=1;r=segment6();warming37=0;}
  trace29("Resume decoder init",r);
  if(!r)continue;
 }
#endif
 if(r&&r!=7)event12("TS decode",r);
#ifdef CINE_APP31
 if(!r&&!resume36&&!maxseg&&pos30+1<n30){
  U duration=starts30[pos30+1]-starts30[pos30];
  U net=found?(U)((decodeStart32-netStart32)/1000):0;
  adjust36(before,duration,net,(U)((now()-decodeStart32)/1000));
 }
#endif
#ifdef CINE_HD
 if(r==7&&jump30){
 pos30=seekIndex30(pos30,n30,jump30);jump30=0;queued=played;r=0;
#ifdef CINE_STREAM_CHECK
 trace29("Seek segment",pos30);
#endif
 continue;
 }
 pos30++;
#endif
 if(r==7)cancelled=1;if(r)break;found++;
 }
#ifdef CINE_HD
finish30:
#ifdef CINE_APP31
 end36=0;stopMovie33(!cancelled&&!r);checkSound35=0;adoptHls33=0;total30=0;hasVideo31=0;seekAt35=0;clearRecent35();
#else
 total30=0;
#endif
#endif
 close9();
 if(handle){if(!r)for(int i=0;i<20&&played!=queued;i++)pause_ms(5);handle=NULL;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 if(cancelled)return 0;
 if(found)return r;
next8:
#ifdef CINE_APP31
 if(choice<options){trace29("HLS choice width",modes8[choice].width);trace29("HLS choice height",modes8[choice].height);}
#endif
 if(choice<options){if(keys()&0x2000)return 0;add(base,modes8[choice++].uri);goto retry8;}
 return r?r:14;
}
static int play_url6(char *url){
 if(!rangeSource39(url)||(!camMedia39(url)&&!minas39(url)&&!supported6(url)))return 13;
 const char *end=url+strcspn(url,"?#");
 http12=0;
 return end-url>=5&&!memcmp(end-5,".m3u8",5)?hls6(url,0):remote_movie(url);
}
#include "upbolt17.h"
static int source10(const char *url,char *out){
 *out=0;
 if(source17(url)!=6)return 16;
 if(supported6(url)){add(out,url);return 0;}
 int r=load6(url,2);if(r)return r;
 if(!len6||len6>=sizeof list6||!upbolt17((char*)block6,out)||source17(out)!=6)return 12;
 return 0;
}
#ifdef CINE_APP31
#include "prepare40.h"
#endif
static int select9,original35,lastHttp29;
static void showSource29(int id);
static int provider6(int index){
 lastHttp29=0;
 if(index<0||index>=128)return 16;
 int last=16,end=firstOriginal35[index];
 showSource29(6);
 for(int j=0;j<end&&providers[index][j][0];j++){
  char result[512];
  if(keys()&0x2000)return 0;
#ifdef CINE_APP31
  if(usePrepared40(providers[index][j],result)){
   trace29("Prepared BR source",1);
   last=play_url6(result);
   if(!last||firstFrame31)return last;
   if(keys()&0x2000)return 0;
  }
#endif
  last=source10(providers[index][j],result);
  if(keys()&0x2000)return 0;
  if(!last)last=play_url6(result);
  if(last==18)lastHttp29=http12;
  if(!last||firstFrame31)return last;
 }

 return last;
}
#ifdef TEST_TRANSPORT
#include "segments.h"
static __attribute__((unused)) int probe6(void){
 int r=load6(WEBTEST,2);if(r)return r;
 if(!prefix6((char*)block6,"#EXTM3U"))return 14;
 char *l=(char*)block6;
 while(*l){char *p=line6(&l);if(!*p||*p=='#')continue;
 char addr[512];if(!absolute6(addr,p,WEBTEST))return 14;
 r=load6(addr,2);return r?r:len6>188&&block6[0]==71&&block6[188]==71?0:14;}
 return 14;
}
static int sample6(void){
 const unsigned char *data[]={part0,part1,part2};U sizes[]={sizeof part0,sizeof part1,sizeof part2};
 played=queued=paused=0;previous=keys();void *h=NULL;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);
 int r=0;for(int i=0;i<3&&!r;i++){len6=sizes[i];memcpy(block6,data[i],len6);r=segment6();}
 close9();
 if(handle){handle=NULL;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 return r==7?0:r;
}

#endif
