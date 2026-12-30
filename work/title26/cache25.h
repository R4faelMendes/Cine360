static char cachedHost25[160];
static U cachedIp25;
static unsigned long long cachedAt25;
static U cached25(const char *name,unsigned long long t){
 return cachedIp25&&t>=cachedAt25&&t-cachedAt25<30000000ULL&&!strcmp(name,cachedHost25)?cachedIp25:0;
}
static void remember25(const char *name,U ip,unsigned long long t){
 if(!ip||strlen(name)>=sizeof cachedHost25){cachedIp25=0;return;}
 memcpy(cachedHost25,name,strlen(name)+1);cachedIp25=ip;cachedAt25=t;
}
