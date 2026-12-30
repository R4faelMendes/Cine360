static unsigned long long fail23;
static int skip23(int id,int manual,unsigned long long at){
 if(id!=2||manual||!fail23)return 0;
 if(at<fail23||at-fail23>=120000000ULL){fail23=0;return 0;}
 return 1;
}
static void record23(int id,int status,unsigned long long at){
 if(id==2){if(status==521)fail23=at;else if(status==200)fail23=0;}
}
