// Use the console HDD, then its title cache. Never write viewing data into
// the game folder, which can travel to another console on a USB drive.
#include "history37.h"
#ifdef CINE_API_CHECK
#define WATCH_FILE37 "Cine360-history-test37.bin"
#else
#define WATCH_FILE37 "Cine360-history.bin"
#endif
static U openWatch37(void){
 U h=0;
 if(historyStore37!=2){
  const char *file="\\Device\\Harddisk0\\Partition1\\" WATCH_FILE37;
  struct {W len,cap;const char *ptr;} name={(W)strlen(file),(W)(strlen(file)+1),file};
  struct {U root;void *name;U attrib;} attr={0,&name,0};
  U io[2]={0};
  int status=NtCreateFile(&h,0xc0100000,&attr,io,NULL,128,1,3,0x60);
  if(status>=0&&h&&h!=~0u){historyStore37=1;return h;}
  if(historyStore37==1)return 0;
 }
 h=CreateFileA("cache:\\" WATCH_FILE37,0xc0000000,1,0,4,128,0);
 if(h&&h!=~0u){historyStore37=2;return h;}
 return 0;
}
static int historyIO37(int write,U page,History37 *data){
 U h=openWatch37();if(!h)return 0;
 int64_t offset=(int64_t)page*sizeof *data;
 U io[2]={0};
 int rc=write?NtWriteFile(h,0,0,0,io,data,sizeof *data,&offset):
              NtReadFile(h,0,0,0,io,data,sizeof *data,&offset);
 NtClose(h);return !rc&&io[1]==sizeof *data;
}
static void historyList37(void){
 static unsigned char used[CAP33];
 memset(used,0,sizeof used);
 tab=row=0;home30=0;section30=4;sort31=3;
 for(int t=0;t<2;t++)sizes33[t]=length33[t]=cursor33[t]=unchecked33[t]=0;
 for(U j=0;j<history37.count;j++){
  U key=history37.items[j].id,slot=(key*2654435761u)>>16;
  while(hash33[slot]){
   U i=hash33[slot]-1;
   if(digits(ids[i])==key){
    if(!used[i]){
     used[i]=1;visibleIds33[0][sizes33[0]++]=i;
    }
    break;
   }
   slot=(slot+1)&65535u;
  }
 }
}
static const Play37 *latest37(int i){
 return i<0||(U)i>=count?NULL:played37(digits(ids[i]),0,0,1);
}
static const Play37 *episode37(unsigned ep){
 return sn&&ep>=en?NULL:played37(digits(ids[current()]),sn?seasons[ss]:0,sn?epnum[ep]:0,0);
}
