static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}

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

