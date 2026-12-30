#define close9() ((void)0)
#include <stdio.h>
#include <string.h>
static char block6[1024],list6[1024],frame[4];static unsigned len6;
static int played,queued,paused,previous,cb,http12,scenario,reads,attempts;
static void *handle;
static struct {char uri[10];} modes8[2]={{"bad"},{"good"}};
#define add strcpy
#define prefix6(s,t) (!strncmp(s,t,strlen(t)))
#define find5 strstr
#define event12(a,b) ((void)0)
#define XAudioRegisterRenderDriverClient(a,b) (-1)
#define XAudioUnregisterRenderDriverClient(a) ((void)0)
#define pause_ms(n) ((void)0)
#define absolute6(d,s,b) (strcpy(d,s)!=NULL)
static int keys(void){return scenario==4?8192:0;}
static int variants8(char*s,char*b){(void)s;(void)b;return 2;}
static int segment6(void){attempts++;return scenario==2&&attempts==1?8:scenario==5?7:0;}
static int load6(const char*s,int mode){
 (void)mode;http12=200;
 if(!strcmp(s,"part")){
 reads++;
 if(scenario==1){http12=0;return 7;}
 if(scenario==3&&reads==1){http12=503;return 18;}
 if(scenario==7&&reads<3)return 14;
 if(scenario==8&&reads==1){http12=408;return 18;}
 if(scenario==6){http12=403;return 18;}
 return 0;
 }
 strcpy(block6,!strcmp(s,"master")?"#EXTM3U\n#EXT-X-STREAM-INF:1\nbad\n":"#EXTM3U\npart\n#EXT-X-ENDLIST\n");
 len6=strlen(block6);return 0;
}
#include "engine21.inc"
#include "availability23.h"
int main(void){
 record23(2,521,100);
 if(!skip23(2,0,101)||skip23(2,2,101)||skip23(8,0,101)||skip23(6,0,101)||skip23(2,0,120000100))return 10;
 record23(2,521,500);record23(2,200,550);
 if(skip23(2,0,600))return 11;
 puts("521 checks OK");
 (void)cb;int errors=0;
 int codes[]={0,7,0,0,0,0,18,0,0},expected[]={1,3,2,2,0,1,1,3,2};
 for(scenario=0;scenario<9;scenario++){
 reads=attempts=0;int r=hls6(scenario==2?"master":"good",0);
 if(r!=codes[scenario]||reads!=expected[scenario]){printf("case %d status %d reads %d\n",scenario,r,reads);errors++;}
 }
 printf("passed %d/9\n",9-errors);return errors;
}
