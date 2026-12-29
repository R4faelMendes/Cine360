extern int script11(const char*,const char*,char*);
static const char demo11[]="<video id='test'></video><script>document.addEventListener('DOMContentLoaded',function(){var v=document.querySelector('#test');Promise.resolve('" WEBTEST "').then(function(url){setTimeout(function(){v.src=url},5)})})</script>";
static char page11[196608];
static int trial11(const char *url,int local,char *out){
 if(local){int n=script11(demo11,"https://devstreaming-cdn.apple.com/",out);return n==1&&!memcmp(out,WEBTEST,sizeof WEBTEST)?1:-1;}
 if(!*url||strlen(url)>499)return -1;
 int r=load6(url,2);if(r||!len6||len6>=sizeof page11)return -4;
 memcpy(page11,block6,len6+1);
 // Only include a same-origin static /assets/*.js reference, never a third-party URL.
 char *s=find5(page11,"<script src=\"/assets/");
 if(s){
 char path11[164]="/assets/",full[512];
 char *e=s;while(*e&&((*e>='a'&&*e<='z')||(*e>='A'&&*e<='Z')||(*e>='0'&&*e<='9')||*e=='-'||*e=='_'||*e=='.'))e++;
 if(e-s>3&&e-s<150&&!memcmp(e-3,".js",3)&&prefix6(e,"\"></script>")){
 memcpy(path11+8,s,e-s);path11[8+e-s]=0;
 if(absolute6(full,path11,url)&&same10(url,full)&&!load6(full,2)&&len6&&len6<=49152&&!find5((char*)block6,"</script")&&strlen(page11)+len6+20<sizeof page11){
 char *a=s-(sizeof("<script src=\"/assets/")-1);
 char *tail=e+sizeof("\"></script>")-1;
 memmove(a+17+len6,tail,strlen(tail)+1);
 memcpy(a,"<script>",8);memcpy(a+8,block6,len6);memcpy(a+8+len6,"</script>",9);
 }
 }}
 char raw[512];r=script11(page11,url,raw);
 if(r!=1)return r;
 if(!absolute6(out,raw,url)||strlen(out)>499||target6(out,0)||!supported6(out))return -3;
 return 1;
}
