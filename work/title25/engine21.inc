static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}

static int hls6(const char *link,int maxseg){
 char base[512],next[512];add(base,link);
 int r=0,found=0;
 int options=0,choice=0,cancelled=0;
retry8:
 r=load6(base,2);event12("HLS playlist",r);
 if(!r&&len6<sizeof list6&&prefix6((char*)block6,"#EXTM3U")){
 memcpy(list6,block6,len6+1);
 if(!options&&find5(list6,"#EXT-X-STREAM-INF:")){options=variants8(list6,base);if(!options)return 14;goto next8;}
 if(!find5(list6,"#EXT-X-ENDLIST")||find5(list6,"#EXT-X-KEY")||find5(list6,"#EXT-X-MAP")||find5(list6,"#EXT-X-BYTERANGE"))r=14;
 }else if(!r)r=14;
 if(r)goto next8;
 played=queued=paused=0;previous=keys();void *h=NULL;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);
 char *cur=list6;
 while(*cur&&(!maxseg||found<maxseg)){
 char *l=line6(&cur);if(!*l||*l=='#')continue;
 if(keys()&0x2000){cancelled=1;break;}
 if(!absolute6(next,l,base)){r=14;break;}
 r=load6(next,2);
 if(r==7||r==8||(r==18&&(http12==502||http12==503||http12==504))){
 for(int i=0;i<5;i++){if(keys()&0x2000){cancelled=1;break;}pause_ms(50);}
 if(cancelled)break;
 r=load6(next,2);
 }
 if(r)break;
 r=segment6();event12("TS decode",r);if(r==7)cancelled=1;if(r)break;found++;
 }
 close9();
 if(handle){if(!r)for(int i=0;i<20&&played!=queued;i++)pause_ms(5);handle=NULL;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 if(cancelled)return 0;
 if(found)return r;
next8:
 if(choice<options&&choice<3){if(keys()&0x2000)return 0;add(base,modes8[choice++].uri);goto retry8;}
 return r?r:14;
}


