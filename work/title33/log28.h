extern int NtWriteFile(U,U,U,U,U*,const void*,U,int64_t*);
extern int NtQueryInformationFile(U,U*,void*,U,U);
extern int NtClose(U);
static U output28(const char *file,U mode){
 char name[80];
 if(strlen(file)>60)return 0;
 memcpy(name,"game:\\",6);memcpy(name+6,file,strlen(file)+1);
 U h=CreateFileA(name,0x40000000,1,0,mode,128,0);
 if(!h||h==~0u){
  memcpy(name,"cache:\\",7);memcpy(name+7,file,strlen(file)+1);
  h=CreateFileA(name,0x40000000,1,0,mode,128,0);
 }
 return h;
}

// Each run gets a new file. Close every line so a later crash leaves a trace.
// A write-only file cannot always be queried for its length on this target.
static void writeLine33(const char *line){
 static U written;
 extern int DbgPrint(const char *,...);
 const char *p=line;while(*p&&*p!=37)p++;if(!*p)DbgPrint(line);
 U size=strlen(line);
 if(!size||size>4096||written>1048576-size)return;
 U h=output28(LOG28,written?4:2);
 if(!h||h==~0u)return;
 int64_t off=written;U io[2]={0};
 if(!NtWriteFile(h,0,0,0,io,line,size,&off)&&io[1]==size)written+=size;
 else DbgPrint("Cine360 log write failed");
 NtClose(h);
}
// The display thread can report a Guide failure while an HTTP event is written.
static void log6(const char *line){
 static unsigned lock;
 while(__atomic_exchange_n(&lock,1,__ATOMIC_ACQUIRE))pause_ms(1);
 writeLine33(line);__atomic_store_n(&lock,0,__ATOMIC_RELEASE);
}
