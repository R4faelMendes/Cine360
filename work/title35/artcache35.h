// A single bounded, optional file holds JPEGs only. No titles, signed
// addresses, playback data or account information are stored.
#include "files.h"
extern int NtReadFile(U,U,U,U,U*,void*,U,int64_t*);
extern int NtWriteFile(U,U,U,U,U*,const void*,U,int64_t*);
extern int NtClose(U);
enum {SLOT35=65536};
static U artFile35;
static unsigned char diskBlock35[SLOT35];
static int64_t posterLocation35(const char *key){
 U hash=2166136261u;
 while(*key)hash=(hash^(unsigned char)*key++)*16777619u;
 return (int64_t)(hash%251)*SLOT35;
}
static int openArt35(void){
 if(!artFile35){
  artFile35=CreateFileA("game:\\Cine360-art35.bin",0xc0000000,1,0,4,128,0);
  if(!artFile35||artFile35==~0u)artFile35=CreateFileA("cache:\\Cine360-art35.bin",0xc0000000,1,0,4,128,0);
  if(!artFile35)artFile35=~0u;
 }
 return artFile35!=~0u;
}
static int64_t placement35;
static int cachedArt35(const char *key){
 if(!openArt35()||strlen(key)>=64)return 0;
 // A second slot avoids repeat downloads when two visible posters collide.
 int64_t primary=posterLocation35(key);placement35=primary;
 for(int slot=0;slot<2;slot++){
  int64_t pos=(primary+slot*SLOT35)%(251*SLOT35);U io[2]={0};
  if(NtReadFile(artFile35,0,0,0,io,diskBlock35,SLOT35,&pos)||io[1]<72||
     memcmp(diskBlock35,"C35A",4)){placement35=pos;return 0;}
  if(memcmp(diskBlock35+8,key,strlen(key)+1))continue;
  placement35=pos;U n=0;memcpy(&n,diskBlock35+4,4);
  if(n<4||n>SLOT35-72||n+72>io[1])return 0;
  memcpy(block6,diskBlock35+72,n);len6=n;return 1;
 }
 return 0;
}
static void saveArt35(const char *key){
 if(!openArt35()||strlen(key)>=64||len6>SLOT35-72)return;
 int64_t pos=placement35;U io[2]={0};
 memset(diskBlock35,0,72);memcpy(diskBlock35,"C35A",4);
 memcpy(diskBlock35+4,&len6,4);memcpy(diskBlock35+8,key,strlen(key)+1);
 memcpy(diskBlock35+72,block6,len6);
 if(NtWriteFile(artFile35,0,0,0,io,diskBlock35,len6+72,&pos)||io[1]!=len6+72){
  NtClose(artFile35);artFile35=~0u;
 }
}
