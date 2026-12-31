#include <string.h>
#include <stdio.h>
#include "adapter.h"
static char html[256*1024];
int main(int argc,char **argv){
 char out[512];
 if(js7("<source data-src=\"/test.mp4\">",out)!=1||strcmp(out,"/test.mp4"))return 2;
 if(js7("window.playerConfig = {\"video\":{\"hlsUrl\":\"/one.m3u8\"}};",out)!=1||strcmp(out,"/one.m3u8"))return 3;
 puts("Duktape 2/2");
 for(int i=1;i<argc;i++){
 FILE*f=fopen(argv[i],"rb");if(!f)return 4;
 size_t n=fread(html,1,sizeof(html)-1,f);fclose(f);html[n]=0;
 printf("%s %d\n",argv[i],js7(html,out));
 }
 return 0;
}
