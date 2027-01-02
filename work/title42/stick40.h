// Dominant axis, with a smaller release threshold to avoid drift and
// diagonal repeats. The movie clock only sees physical buttons.
static U direction40(U last,int x,int y){
 int ax=x<0?-x:x,ay=y<0?-y:y;
 if((last&12)&&ax>=9500&&ay<ax+3500)return x<0?4:8;
 if((last&3)&&ay>=9500&&ax<ay+3500)return y<0?2:1;
 if(ax<15500&&ay<15500)return 0;
 return ax>ay?(x<0?4:8):(y<0?2:1);
}
