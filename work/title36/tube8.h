/* Adapted from Tube360 v0.4.1 ItemGrid and yt/media.hpp.
 * Copyright (c) 2026 Pedro Henrique Quadro. MIT, see Tube360.txt. */
static __attribute__((unused)) int grid8(int pos,int count,int key,int *col){
 if(count<1)return 0;
 int first=pos/3*3;
 if(key&12){
 int dest=pos+((key&4)?-1:1);
 if(dest>=first&&dest<first+3&&dest<count){*col=dest%3;return dest;}
 return pos;
 }
 int line=first+((key&1)?-3:3);
 if(line<0||line>=count)return pos;
 return line+*col<count?line+*col:count-1;
}
typedef struct {char uri[512];unsigned rank,bw,width,height;} Mode8;
static Mode8 modes8[8];
static int variants8(char *text,const char *base){
 char *cur=text,*attrs=NULL;int count=0;
 while(*cur){
 char *l=line6(&cur);
 if(prefix6(l,"#EXT-X-STREAM-INF:")){attrs=l;continue;}
 if(!attrs||!*l||*l=='#')continue;
 char *a=attrs;attrs=NULL;
 char *res=find5(a,"RESOLUTION="),*fps=find5(a,"FRAME-RATE="),*bw=find5(a,"BANDWIDTH=");
 char *codecs=find5(a,"CODECS="),*avc=find5(a,"avc1.");
 if(codecs&&!find5(codecs,"avc1"))continue;
 if(avc&&!prefix6(avc,"42")&&!prefix6(avc,"4d")&&!prefix6(avc,"4D")&&!prefix6(avc,"64"))continue;
 if(fps&&digits(fps)>60)continue;
 unsigned w=0,h=0;
 if(res){char *x=find5(res,"x");if(!x)continue;w=digits(res);h=digits(x);
 if(!w||!h||w>1920||h>1080)continue;}
 Mode8 m={0};m.width=w;m.height=h;if(!absolute6(m.uri,l,base))continue;
#if defined(CINE_APP31) && !defined(CINE_STREAM_CHECK)
 if(source17(m.uri)!=6)continue;
#endif
 m.rank=(avc?(prefix6(avc,"42")?12:8):0)+(find5(a,"mp4a.40.2")?4:0)+(h&&h<=360?2:h?1:0);
 if(fps&&digits(fps)>30){m.rank=h&&h<=360?30:0;}else m.rank++;if(w>864||h>576)m.rank=0;
 #ifdef CINE_HD
 if(!quality30&&h)m.rank+=1200-h;
 if(quality30&&h){
  // Prefer full-resolution film and TV sources. A native 720p60 option
  // takes precedence over a more expensive 1080p50/60 rendition.
  int highRate=h>720&&fps&&digits(fps)>30;
  m.rank=(h<=quality30?3000+h:2000-h)+m.rank;
  if(highRate&&h<=quality30)m.rank=3640;
#ifdef CINE_APP31
  // Begin within 720p decoding cost. The output mode remains independent.
  // Adapt to the actual decode and network budget once the clock is running.
  if(w<=1280&&h<=720)m.rank+=1600;
#endif
 }
#endif
 int light=0;
#ifdef CINE_HD
 light=quality30==0;
#endif
 m.bw=bw?digits(bw):0;if(light&&!m.bw)m.bw=0xffffffff;
 int j=0;while(j<count&&(modes8[j].rank>m.rank||(modes8[j].rank==m.rank&&(light?modes8[j].bw<=m.bw:modes8[j].bw>=m.bw))))j++;
 if(j==8)continue;
 if(count<8)count++;
 for(int k=count-1;k>j;k--)modes8[k]=modes8[k-1];
 modes8[j]=m;
 }
 return count;
}
