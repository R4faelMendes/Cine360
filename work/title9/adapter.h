#include "duk/duktape.h"
static const char program7[]=
#include "resolve.inc"
;
int cine_timeout(void *p){return ++*(unsigned*)p>180;}
static int js7(const char *s,char *out){
 unsigned count=0;out[0]=0;
 duk_context *d=duk_create_heap(NULL,NULL,NULL,&count,NULL);
 if(!d)return -1;
 int ok=-1;
 if(!duk_peval_string(d,program7)){
 duk_push_string(d,s);
 if(!duk_pcall(d,1)){
 const char *v=duk_get_string(d,-1);ok=0;
 if(v&&*v&&strlen(v)<500){memcpy(out,v,strlen(v)+1);ok=1;}
 }}
 duk_destroy_heap(d);return ok;
}
