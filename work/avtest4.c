#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "avplayer.h"
static int seen,samples,peak;
static void pcm_out(short *p,unsigned n,unsigned ch){samples+=n;for(int i=0;i<n*ch;i++)if(abs(p[i])>peak)peak=abs(p[i]);}
static int present(unsigned char *pic,unsigned w,unsigned h,unsigned delay){seen++;return 0;}
int main(int argc,char **argv){
 for(int j=1;j<argc;j++){FILE *fp=fopen(argv[j],"rb");if(!fp)return 1;
 fseek(fp,0,SEEK_END);long n=ftell(fp);rewind(fp);seen=0;
 unsigned char *data=calloc(1,n+64);fread(data,1,n,fp);
 Media src={fp,0,n};int r=strstr(argv[j],".ts")?ts_video(data,n):mp4_video(&src);
 printf("%s %d frames status %d\n",argv[j],seen,r);printf("PCM frames %d peak %d\n",samples,peak);free(data);fclose(fp);}
}

