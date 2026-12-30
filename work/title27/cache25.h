typedef struct {char name[160];U ip;unsigned long long at;} DnsEntry27;
static DnsEntry27 dns27[8];
static unsigned slot27;
static DnsEntry27 *lookup27(const char *name){
 for(unsigned i=0;i<8;i++)if(dns27[i].ip&&!strcmp(name,dns27[i].name))return &dns27[i];
 return NULL;
}
static U cached25(const char *name,unsigned long long t){
 DnsEntry27 *e=lookup27(name);
 return e&&t>=e->at&&t-e->at<30000000ULL?e->ip:0;
}
static void remember25(const char *name,U ip,unsigned long long t){
 if(!name||!*name||strlen(name)>=sizeof dns27[0].name)return;
 DnsEntry27 *e=lookup27(name);
 if(!e&&!ip)return;
 if(!e)e=&dns27[slot27++%8];
 memcpy(e->name,name,strlen(name)+1);e->ip=ip;e->at=t;
}
