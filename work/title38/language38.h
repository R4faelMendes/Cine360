#ifndef LANG38_H
#define LANG38_H
// ISO 639-2 in MP4 mdhd and the MPEG-TS ISO_639_language_descriptor.
// A single untagged track may inherit a provider's explicit BR/dubbed label.
static int language38(const unsigned char *lang){
 if(!memcmp(lang,"por",3))return 1;
 if(!lang[0]||!memcmp(lang,"und",3)||!memcmp(lang,"000",3)||!memcmp(lang,"@@@",3)||
    (lang[0]==96&&lang[1]==96&&lang[2]==96))return 0;
 return -1;
}
static int track38(int language,unsigned total){
 return language==1||(!language&&total==1);
}
// Find an in-packet PMT and prefer its Portuguese AAC PID. Return -1 when
// no PMT is available and -2 for a conflicting or ambiguous audio selection.
static int audioPid38(const unsigned char *ts,unsigned len){
 for(unsigned off=0;off+188<=len&&off<188*80;off+=188){
  const unsigned char *p=ts+off;
  if(p[0]!=71||(p[1]&192)!=64||(p[3]&208)!=16)continue;
  unsigned k=4;if(p[3]&32)k+=p[4]+1;if(k>=188)continue;
  k+=p[k]+1;
  if(k+12>188||p[k]!=2||(p[k+1]&240)!=176)continue;
  unsigned size=((p[k+1]&15u)<<8)+p[k+2];
  if(size<13||k+3+size>188)continue;
  unsigned end=k+size-1,at=k+12+((p[k+10]&15u)<<8)+p[k+11];
  int only=-1;unsigned tracks=0;
  while(at+5<=end){
   unsigned next=at+5+((p[at+3]&15u)<<8)+p[at+4];
   if(next>end)return -2;
   if(p[at]==15){
    int pid=((p[at+1]&31)<<8)+p[at+2],lang=0;tracks++;
    for(unsigned u=at+5;u+2<=next;){
     unsigned stop=u+2+p[u+1];if(stop>next)return -2;
     if(p[u]==10&&p[u+1]>=4)lang=language38(p+u+2);
     u=stop;
    }
    if(lang==1)return pid;
    if(lang==0)only=pid;
   }
   at=next;
  }
  if(tracks)return tracks==1&&only>=0?only:-2;
 }
 return -1;
}
static int hlsLanguage38(const char *list){
 const char *p=list;
 while((p=strstr(p,"#EXT-X-MEDIA:"))){
  const char *end=strchr(p,'\n');if(!end)end=p+strlen(p);
  const char *type=strstr(p,"TYPE=AUDIO"),*lang=strstr(p,"LANGUAGE=\"");
  if(type&&type<end&&lang&&lang<end){
   lang+=10;
   if(prefix6(lang,"pt\"")||prefix6(lang,"pt-BR\"")||prefix6(lang,"pt-br\"")||
      prefix6(lang,"por\"")||prefix6(lang,"und\"")){p=end;continue;}
   return 0;
  }
  p=end;
 }
 return 1;
}
#endif
