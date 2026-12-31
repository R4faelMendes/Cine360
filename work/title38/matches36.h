// An optional, bounded cache of metadata checks. No playback URLs,
// tokens, playback history or credentials. The detail request remains live.
extern int NtWriteFile(U,U,U,U,U*,const void*,U,int64_t*);
typedef struct {U id,season,minute,check;} Match36;
static Match36 matches36[CAP33];
static U matchMinute36(void){return (U)(now()/60000000);}
static U matchHash36(Match36 m){return (m.id*2654435761u)^m.season^(m.minute*16777619u)^0x43333641u;}
static U openMatches36(void){
 U h=CreateFileA("game:\\Cine360-br38.bin",0xc0000000,1,0,4,128,0);
 if(!h||h==~0u)h=CreateFileA("cache:\\Cine360-br38.bin",0xc0000000,1,0,4,128,0);
 return h==~0u?0:h;
}
static void readMatches36(void){
 U h=openMatches36();if(!h)return;
 U io[2]={0};int64_t off=0;
 int rc=NtReadFile(h,0,0,0,io,matches36,sizeof matches36,&off);NtClose(h);
 if(rc||io[1]>sizeof matches36)return;
 U minute=matchMinute36(),n=0;
 for(U i=0;i<io[1]/sizeof(Match36);i++){
  Match36 m=matches36[i];
  if(!m.id||m.check!=matchHash36(m))continue;
  if(m.season<100000&&minute-m.minute<4320)n+=confirm36(m.id,m.season);
  // Never hide a newer positive result based on an old miss.
  if(m.season==~0u&&minute-m.minute<1440&&i<count&&!have32[i]&&digits(ids[i])==m.id)have32[i]=-1;
 }
 trace29("Upbolt cached",n);
}
static void saveMatch36(U i,int valid){
 if(i>=count)return;
 U id=digits(ids[i]),slot=i;
 if(!id||(!valid&&matches36[slot].id!=id))return;
 Match36 m={0};
 if(valid){
  m.id=id;m.season=valid>0?chosenSeason36[i]:~0u;m.minute=matchMinute36();m.check=matchHash36(m);
 }
 U h=openMatches36();if(!h)return;
 U io[2]={0};int64_t off=slot*sizeof m;
 if(!NtWriteFile(h,0,0,0,io,&m,sizeof m,&off)&&io[1]==sizeof m)matches36[slot]=m;
 NtClose(h);
}
