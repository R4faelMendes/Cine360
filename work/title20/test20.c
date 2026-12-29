#include <stdio.h>
#include <stdint.h>
typedef unsigned U;
static U time6[2049],nclock6;
#include "timing20.h"
int main(int argc,char **argv){
 for(int a=1;a<argc;a++){
 FILE *f=fopen(argv[a],"rb");if(!f)return 1;
 unsigned char p[188];U n=0;
 while(fread(p,1,188,f)==188&&n<2048){
 U k=4;if(p[3]&32)k+=1+p[4];
 if(k+14>188||!(p[1]&64)||p[k]||p[k+1]||p[k+2]!=1||p[k+3]!=224)continue;
 unsigned char *q=p+k+9;
 time6[n++]=((U)(q[0]&14)<<29)|((U)q[1]<<22)|((U)(q[2]&254)<<14)|((U)q[3]<<7)|(q[4]>>1);
 }
 fclose(f);if(n!=48)return 2;
 U old=time6[1]-time6[0];old=old&&old<=9000?old*100/9:40000;
 U us=cadence20(n,40000);
 printf("%s frames=%u old=%u new=%u us\n",argv[a],n,old,us);
 U expect[]={0,41667,33333,16667};if(a>3||us!=expect[a]||nclock6!=48)return 3;
 }
 time6[0]=0xfffffe00u;time6[1]=time6[0]+3000u;if(cadence20(2,0)!=33333)return 4;
 time6[0]=time6[1]=50;if(cadence20(2,40000)!=40000||nclock6)return 5;
 short src[2048],dst[6144];for(U i=0;i<2048;i++)src[i]=(short)(i-1024);
 U rates[]={16000,22050,24000,32000,44100,48000};
 for(U c=1;c<=2;c++)for(U r=0;r<6;r++){
 U n=resample20(src,1024,c,rates[r],dst);if(n!=1024*48000/rates[r])return 6;
 for(U i=0;i<n;i++){U j=i*rates[r]/48000;if(dst[2*i]!=src[j*c]||dst[2*i+1]!=src[(j+1)*c-1])return 7;}
 }
 puts("12 audio comparisons OK");return 0;
}
