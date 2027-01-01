#define CINE_HD 1
static U total30,current30,quality30=1080,starts30[8193];
static int jump30;
#ifdef CINE_APP31
static U resumeMs37;
#endif
static __attribute__((unused)) int resumeIndex37(U at,int n){
 if(n<=1||at>=total30)return 0;
 int low=0,high=n;
 while(high-low>1){int mid=(low+high)/2;if(starts30[mid]<=at)low=mid;else high=mid;}
 return low;
}
static uint64_t overlay30;
static char *segments30[8192];
static char *line6(char **);
static void bar30(void);
static U duration36(const char *s){
  U sec=digits(s+8);if(sec>3600)return ~0u;
  U duration=sec*1000;const char *p=s+8;while(*p>='0'&&*p<='9')p++;
  if(*p=='.'){p++;for(int m=100;m&&*p>='0'&&*p<='9';m/=10)duration+=m*(*p++-'0');}
  return duration;
}
static int index30(char *cur){
 int n=0;U duration=0;total30=0;
 while(*cur){
 char *s=line6(&cur);
 if(!strncmp(s,"#EXTINF:",8)){
  duration=duration36(s);
  if(duration==~0u)return 0;
 }else if(*s&&*s!='#'){
  if(n==8192||total30>86400000)return 0;
  segments30[n]=s;starts30[n++]=total30;total30+=duration?duration:6000;duration=0;
 }
 }
 starts30[n]=total30;return n;
}
static int seekIndex30(int pos,int n,int dir){
 U goal=dir<0?(current30>10000?current30-10000:0):current30+10000;
 // Decode can already be in the next segment while the front picture still
 // belongs to its predecessor. Anchor the jump at the displayed timestamp.
 while(pos>0&&starts30[pos]>current30)pos--;
 while(pos+1<n&&starts30[pos+1]<=current30)pos++;
 if(dir<0){while(pos>0&&starts30[pos]>goal)pos--;}
 else{if(pos+1<n)pos++;while(pos+1<n&&starts30[pos+1]<=goal)pos++;}
 return pos;
}
