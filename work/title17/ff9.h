typedef int (*Render9)(unsigned char*,unsigned,unsigned,unsigned,int*);
int open9(void);
void close9(void);
int decode9(unsigned char*,int,Render9,unsigned,int*);
static int render9(unsigned char *pic,unsigned w,unsigned h,unsigned us,int *count){

#ifdef PROBE9
 return 1;
#endif
 ++*count;unsigned t=timeline6(*count,us);play_audio6(*count,t);return present(pic,w,h,t);
}

