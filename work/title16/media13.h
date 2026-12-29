static unsigned char stream13[2097152];
static unsigned used13;
int append13(const unsigned char *p,size_t n){
 if(!p||!n||n>sizeof stream13-used13)return 0;
 memcpy(stream13+used13,p,n);used13+=n;return 1;
}
static int valid13(void){
 if(!used13||used13%188)return 0;
 for(unsigned i=0;i<used13;i+=188)if(stream13[i]!=0x47)return 0;
 return 1;
}
int read13(const char *base,const char *url,unsigned char **data,unsigned *len,int *status){
 char full[512];if(!absolute6(full,url,base)||!same10(full,base))return 0;
 if(!prefix6(full,"https://vidhigh-play.com/")&&!prefix6(full,"https://lulula.site/")&&!prefix6(full,"https://devstreaming-cdn.apple.com/")&&!prefix6(full,"https://fixture.invalid/"))return 0;
 if(prefix6(full,"https://fixture.invalid/")){
  if(strlen(full)!=strlen("https://fixture.invalid/one.ts")||memcmp(full,"https://fixture.invalid/one.ts",strlen(full)))return 0;
  *data=(unsigned char*)part0;*len=sizeof part0;*status=200;return 1;
 }
 int r=load6(full,2);event12("fetch",r);*status=http12;
 if(r)return http12>=400&&http12<=599;
 *data=block6;*len=len6;*status=200;return 1;
}
static int play13(void){
 if(!valid13())return 14;
 memcpy(block6,stream13,used13);len6=used13;
 played=queued=paused=0;previous=keys();void *h=NULL;
 if(XAudioRegisterRenderDriverClient(&cb,&h)>=0)handle=h;
 memset(frame,0,sizeof frame);int r=segment6();event12("MediaSource TS decode",r);
 if(handle){handle=NULL;pause_ms(20);XAudioUnregisterRenderDriverClient(h);}
 return r==7?0:r;
}
