typedef int (*Render9)(unsigned char*,unsigned,unsigned,unsigned,int*);
int open9(void);
void close9(void);
int decode9(unsigned char*,int,Render9,unsigned,int*);
static int render9(unsigned char *pic,unsigned w,unsigned h,unsigned us,int *count){

#ifdef PROBE9
 return 1;
#endif
 ++*count;unsigned t=timeline6(*count,us);play_audio6(*count,t);
 // Keep decoding and feeding AAC. Skip at most one display update when late.
 static int skipped;
 if(*count==1)skipped=0;
 if(!skipped&&!paused&&*count>1&&t>=10000&&t<=50000&&now()>nextframe+t){
 U k=keys();if(k&0x2000)return 1;
 if(!(k&0x1010)){nextframe+=t;skipped=1;return 0;}
 }
 skipped=0;return present(pic,w,h,t);
}

