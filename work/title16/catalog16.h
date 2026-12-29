#define SAMPLE16 "https://test-streams.mux.dev/x36xhzz/url_6/193039199_mp4_h264_aac_hq_7.m3u8"
typedef struct {char name[88],url[500],key[48];} Stream16;
static Stream16 streams16[128];
static int total16;
static int ext16(const char *s,const char *ext){
 const char *end=s;while(*end&&*end!='?')end++;
 size_t n=strlen(ext);
 return (size_t)(end-s)>=n&&!memcmp(end-n,ext,n);
}
static int parse16(char *p){
 total16=0;
 if(strlen(p)>=3&&!memcmp(p,"\xef\xbb\xbf",3))p+=3;
 char *title=0,*key=0;
 while(*p&&total16<128){
 char *l=line6(&p);
 if(!strncmp(l,"#EXTINF:",8)){
 title=strchr(l,',');key=0;
 if(title){*title++=0;char *a=strstr(l,"tvg-id=\"");
 if(a){a+=8;char *b=strchr(a,'"');if(b&&b>a&&b-a<48){*b=0;key=a;}}}
 continue;
 }
 if(!*l||*l=='#')continue;
 char *t=title,*id=key;title=key=0;
 if(!t||!*t||strlen(t)>=88||strlen(l)>=500||(!ext16(l,".m3u8")&&!ext16(l,".mp4"))||target6(l,0))continue;
 int ok=1;for(char *x=t;*x;x++)if((unsigned char)*x<32)ok=0;
 if(!ok)continue;
 Stream16 *v=streams16+total16++;
 memcpy(v->url,l,strlen(l)+1);memcpy(v->name,t,strlen(t)+1);
 v->key[0]=0;if(id)memcpy(v->key,id,strlen(id)+1);
 }
 return total16;
}
static int match16(const char *key){
 if(!*key)return -1;
 for(int i=0;i<total16;i++)if(!strcmp(streams16[i].key,key))return i;
 return -1;
}
