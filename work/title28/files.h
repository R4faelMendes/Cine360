extern int NtCreateFile(U*,U,void*,U*,void*,U,U,U,U);
static U open_game_file(const char *name,U access,U share,void *sec,U disposition,U flags,U other){(void)sec;(void)flags;(void)other;
 struct {W len,cap;const char *ptr;} str;
 str.len=strlen(name);str.cap=str.len+1;str.ptr=name;
 struct {U root;void *name;U attrib;} attr={0xfffffffd,&str,0x40};
 U fd=0,io[2]={0};
 int result=NtCreateFile(&fd,access|0x100000,&attr,io,NULL,128,share,disposition==2?5:disposition==4?3:1,0x60);
 return result<0?0:fd;
}
#define CreateFileA open_game_file
