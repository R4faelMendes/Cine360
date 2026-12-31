// Host-only tests. No media or credentials required.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "neaacdec.h"
static unsigned total;
static short first[2];
static void pcm_out(short *pcm,unsigned n,unsigned ch){
 assert(ch==2&&n<=2048*6);
 if(n){first[0]=pcm[0];first[1]=pcm[1];}
 total+=n;
}
#include "audio35.h"
static unsigned char backing31[12582912+64],*block6=backing31;
static unsigned len6;
#include "recent35.h"
int main(void){
 Rate35 phase={0};NeAACDecFrameInfo f={0};short input[2048*8]={0};
 f.channels=6;f.samples=6;f.samplerate=24000;
 unsigned char order[]={FRONT_CHANNEL_CENTER,FRONT_CHANNEL_LEFT,FRONT_CHANNEL_RIGHT,BACK_CHANNEL_LEFT,BACK_CHANNEL_RIGHT,LFE_CHANNEL};
 memcpy(f.channel_position,order,sizeof order);
 input[0]=12000;assert(output35(&phase,&f,input)==2&&first[0]==first[1]&&first[1]>4000);
 phase=(Rate35){0};input[0]=0;input[1]=5000;
 assert(output35(&phase,&f,input)==2&&first[0]==2500&&!first[1]);
 memset(input,0,sizeof input);total=0;
 f.channels=2;f.samples=882;f.samplerate=44100;
 for(int i=0;i<100;i++)output35(&phase,&f,input);
 assert(total==48000);
 for(unsigned c=1;c<=8;c++){
  phase=(Rate35){0};f.channels=c;f.samples=c*2048;f.samplerate=8000;
  assert(output35(&phase,&f,input)==12288);
 }
 f.channels=9;assert(!output35(&phase,&f,input)&&audioErrors35==1);
 for(int i=0;i<7;i++){
  len6=188u*30000;memset(block6,i,len6);block6[0]=71;
  retain35(i);assert(bytes35<=MAX_BYTES35);
 }
 assert(!restore35(0)&&restore35(5)&&block6[848]==5&&block6[len6]==0);
 block6[848]=77;assert(restore35(5)&&block6[848]==5);
 clearRecent35();assert(!bytes35&&!restore35(5));
 puts("OK: audio 1-8 channels, centre and stereo, 44.1 to 48 kHz, TS cache and eviction");
}
