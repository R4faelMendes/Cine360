static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}

// Retry transient failures before abandoning a rendition.
static int fetch27(const char *uri){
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
 jump30=0;overlay30=now()+3000000;
 while(pos30<n30&&(!maxseg||found<maxseg)){
 char *l=segments30[pos30];current30=starts30[pos30];
#else
 while(*cur&&(!maxseg||found<maxseg)){
 char *l=line6(&cur);if(!*l||*l=='#')continue;
#endif
 if(keys()&0x2000){cancelled=1;break;}
 if(!absolute6(next,l,base)){r=14;break;}
#ifdef CINE_APP31
 uint64_t netStart32=now();
 int fromCache=restore35(pos30);
 int ahead=fromCache?2:readAhead31(next);
 if(ahead<0){cancelled=1;break;}
 if(!ahead){miss31++;r=fetch27(next);}else r=0;
 netWait32+=(U)((now()-netStart32)/1000);
 if(!r){
  if(!fromCache)retain35(pos30);
  if(seekAt35){trace29("Seek cache or prefetch",ahead);trace29("Seek wait ms",(U)((now()-netStart32)/1000));}
  if(!maxseg||found+1<maxseg){
   int pending=pos30+1;
   while(pending<n30&&lookupSegment35(pending))pending++;
   if(pending<n30)queueVideo31(base,segments30[pending]);
  }
 }
#else
 r=fetch27(next);
#endif
 if(r==-1){cancelled=1;break;}
 if(r)break;
#ifdef CINE_APP31
 uint64_t decodeStart32=now();
 U startDecode33=decoded33;
 checkSound35=!found&&!movieThread33&&!seekAt35;
#endif
 r=segment6();event12("TS decode",r);
#ifdef CINE_APP31
 if(!found||found%30==0){
  trace29("Segment elapsed ms",(U)((now()-decodeStart32)/1000));
  trace29("Segment decoded",decoded33-startDecode33);
  extern int threads34(void);trace29("FFmpeg frame workers",threads34());
  trace29("Segment wait total ms",netWait32);
  trace29("Audio channels",audioChannels35);trace29("Audio Hz",audioRate35);
  trace29("Stereo frames",audioFrames35);trace29("Audio errors",audioErrors35);
  trace29("Source width",sourceWidth30);trace29("Source height",sourceHeight30);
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
 stopMovie33(!cancelled&&!r);checkSound35=0;adoptHls33=0;total30=0;hasVideo31=0;seekAt35=0;clearRecent35();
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
 if(choice<options&&choice<3){trace29("HLS choice width",modes8[choice].width);trace29("HLS choice height",modes8[choice].height);}
#endif
 if(choice<options&&choice<3){if(keys()&0x2000)return 0;add(base,modes8[choice++].uri);goto retry8;}
 return r?r:14;
}


