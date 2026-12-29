#include <stdio.h>
#include <string.h>
#include <assert.h>
static int prefix6(const char *s,const char *p){while(*p)if(*s++!=*p++)return 0;return 1;}
static char host6[160],path[700];static int post,range_mode;
#define add strcpy
static int target6(const char *src,int mode){
 if(!prefix6(src,"https://"))return 13;
 const char *s=src+8,*p=s;int dot=0;
 for(;*p&&*p!='/';p++){
 char c=*p;if(c=='.')dot=1;
 else if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-'))return 13;
 }
 if(!dot||p-s>=155||*p!='/'||p[-1]<'a'||strlen(p)>600)return 13;
 for(const char *x=p;*x;x++)if(*x<33||*x>126||*x=='\\'||*x=='#')return 13;
 memcpy(host6,s,p-s);host6[p-s]=0;add(path,p);range_mode=mode;post=0;return 0;
}


static char *line6(char **ptr){
 char *s=*ptr,*p=s;while(*p&&*p!='\n'&&*p!='\r')p++;
 if(*p)*p++=0;while(*p=='\n'||*p=='\r')p++;*ptr=p;return s;
}

#include "catalog16.h"
typedef int (*Render9)(unsigned char*,unsigned,unsigned,unsigned,int*);
extern int open9(void),decode9(unsigned char*,int,Render9,unsigned,int*);
extern void close9(void);
static int render(unsigned char *p,unsigned w,unsigned h,unsigned delay,int *count){
 (void)delay;assert(p&&w==848&&h==480);++*count;return 0;
}
int main(void){
 char sample[]="\xef\xbb\xbf#EXTM3U\r\n#EXTINF:-1 tvg-id=\"123-1-2\",Serie\r\nhttps://example.org/test.mp4?k=2\n#EXTINF:-1,Filme\n" SAMPLE16;
 assert(parse16(sample)==2);assert(match16("123-1-2")==0&&match16("123")==-1);
 char bad[]="#EXTINF:-1,Bad\nhttp://example.org/test.mp4\n#EXTINF:-1,Bad\nhttps://example.org/page?x=.mp4";
 assert(!parse16(bad));static char many[20000];for(int i=0;i<140;i++)strcat(many,"#EXTINF:-1,Teste\n" SAMPLE16 "\n");
 assert(parse16(many)==128);puts("M3U OK");
 static unsigned char data[200000];FILE*f=fopen("work/test16.264","rb");assert(f);
 int size=(int)fread(data,1,sizeof(data)-64,f);fclose(f);
 int n=0;assert(!open9());assert(!decode9(data,size,render,41667,&n));assert(!decode9(NULL,0,render,41667,&n));close9();printf("848x480 frames=%d\n",n);assert(n==12);
 return 0;
}
