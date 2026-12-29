#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "title7/adapter.h"
int main(int n,char **v){
 char o[512];static char s[196608];
 const char *tests[]={"jwplayer('a').setup({sources:[{file:'a.mp4',label:'360p'},{file:'b.m3u8',label:'480p'}]});","video.src=\"x.mp4\";","hls.loadSource('/h.m3u8');","<script type=\"application/ld+json\">{\"contentUrl\":\"z.mp4\"}</script>","{\"file\":\"http://test/a.mp4\"}","jwplayer('x').setup({file:call()});"};
 const char *expect[]={"b.m3u8","x.mp4","/h.m3u8","z.mp4","",""};
 for(int i=0;i<6;i++)if(js7(tests[i],o)<0||strcmp(o,expect[i])){printf("fail %d\n",i);return 1;}puts("6 OK");
 for(int i=1;i<n;i++){FILE*f=fopen(v[i],"rb");if(!f)return 2;s[fread(s,1,sizeof s-1,f)]=0;fclose(f);printf("%s %d\n",v[i],js7(s,o));}
}
