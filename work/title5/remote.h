static int check(void);
static int remote_read(int64_t off,void *dst,size_t n){
 unsigned char *out=dst;
 while(n){
 if(off<offset5||off>=offset5+loaded5){
 offset5=(U)off;loaded5=0;
 int r=check();if(r||!loaded5)return 1;
 }
 U part=loaded5-((U)off-offset5);if(part>n)part=n;
 memcpy(out,range_data+((U)off-offset5),part);out+=part;off+=part;n-=part;
 }
 return 0;
}
static int remote_movie(char *src){
 if(!src[0])return 11;
 add(path,src);post=0;range_mode=1;media_length=offset5=loaded5=0;
 int r=check();
 if(!r&&media_length){Media m={0,0,media_length};r=play_media(&m);}
 range_mode=0;return r;
}
