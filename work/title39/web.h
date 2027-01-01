#include "pack21.h"
#include "upbolt17.h"

static const char webcode10[]=
#include "web.inc"
;
typedef struct {char kind,url[512],label[64];} Link10;
typedef struct {char title[88],body[1800],url[512];int scripts,n;Link10 links[25];} Page10;
static Page10 web10;
static int same10(const char *a,const char *b){
 if(!prefix6(a,"https://")||!prefix6(b,"https://"))return 0;
 for(unsigned i=8;a[i]&&a[i]==b[i];i++)if(a[i]=='/')return 1;
 return 0;
}
static void value10(duk_context *d,int i,char *buf,unsigned max){
 duk_get_prop_index(d,-1,i);const char *s=duk_get_string(d,-1);
 if(s)copy5(buf,(char*)s,max,0);else *buf=0;
 duk_pop(d);
}
static int parse10(const char *base,const char *html){
 memset(&web10,0,sizeof web10);
 if(strlen(base)>500)return 13;
 add(web10.url,base);
 unsigned count=0;duk_context *d=duk_create_heap(NULL,NULL,NULL,&count,NULL);if(!d)return 17;
 int err=17;
 if(!duk_peval_string(d,webcode10)){
 duk_push_string(d,html);
 if(!duk_pcall(d,1)&&duk_is_array(d,-1)){
 value10(d,0,web10.title,sizeof web10.title);value10(d,1,web10.body,sizeof web10.body);
 duk_get_prop_index(d,-1,2);web10.scripts=duk_get_int(d,-1);duk_pop(d);
 duk_get_prop_index(d,-1,3);
 int n=duk_get_length(d,-1);
 for(int i=0;i<n&&i<24;i++){
 char type[3],raw[512];Link10 *l=&web10.links[web10.n];
 duk_get_prop_index(d,-1,i);value10(d,0,type,3);value10(d,1,raw,sizeof raw);value10(d,2,l->label,sizeof l->label);duk_pop(d);
 if(!absolute6(l->url,raw,base)||strlen(l->url)>499||target6(l->url,0))continue;
 l->kind=type[0];if(l->kind!='v'&&!same10(base,l->url))continue;
 web10.n++;
 }
 err=0;
 }}
 duk_destroy_heap(d);
 char raw[512],url[512];
 if(js7(html,raw)==1&&absolute6(url,raw,base)&&strlen(url)<500&&supported6(url)&&!target6(url,0)){
 int i=0;while(i<web10.n&&memcmp(web10.links[i].url,url,strlen(url)+1))i++;
 if(i==web10.n){Link10 *l=&web10.links[web10.n++];l->kind='v';add(l->url,url);add(l->label,"Player");}
 err=0;
 }
 return err;
}
static int fetch10(const char *url){
 memset(&web10,0,sizeof web10);char base[512];if(strlen(url)>499)return 13;add(base,url);
 int r=load6(base,2);
 record23(source17(base),http12,now());
 if(!r&&source17(base)==9){
 if(!len6||len6>196607||!prepare25(base,(char*)block6))return 12;
 add(path,"/dl");post=2;range_mode=2;r=check();post=0;event12("Vidnest embed",r);
 if(r||!len6||len6>524287)return r?r:17;
 if(!parse25((char*)block6,base,web10.links[0].url))return 12;
 add(web10.url,base);add(web10.title,"Vidnest");add(web10.links[0].label,"Fonte PT-BR");
 web10.links[0].kind='v';web10.n=1;return 0;
 }
 if(r)return r;
 if(!len6||len6>524287)return 17;
   if(source17(base)==2&&source21((char*)block6,web10.links[0].url)){
 add(web10.url,base);add(web10.title,"Lulustream");add(web10.links[0].label,"Fonte PT-BR");
 web10.links[0].kind='v';web10.n=1;return 0;
 }
 if((source17(base)==8||source17(base)==10)&&source21((char*)block6,web10.links[0].url)){
 add(web10.url,base);add(web10.title,"Jodwish");add(web10.links[0].label,"PT-BR / HLS");
 web10.links[0].kind='v';web10.n=1;return 0;
 }
 if(source17(base)==6&&upbolt17((char*)block6,web10.links[0].url)){
 add(web10.url,base);add(web10.title,"Upbolt");add(web10.links[0].label,"PT-BR / HLS");
 web10.links[0].kind='v';web10.n=1;return 0;
 }
 if(len6>196607)return 17;return parse10(base,(char*)block6);
}
static int source10(const char *url,char *out){
 char page[512];add(page,url);*out=0;
 for(int depth=0;depth<3;depth++){
 int r=fetch10(page);if(r)return r;
 int next=-1;
 for(int i=0;i<web10.n;i++){
 Link10 *l=&web10.links[i];
 if(l->kind=='v'){add(out,l->url);return 0;}
 if(l->kind=='f'&&next<0&&same10(page,l->url))next=i;
 }
 if(next<0)break;
 add(page,web10.links[next].url);
 }
 return 12;
}



