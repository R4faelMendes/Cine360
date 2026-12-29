#include "duk/duktape.h"
#include <stdlib.h>
#include <string.h>
static const char engine11[]=
#include "dom11.inc"
;
typedef struct { unsigned ticks,used; } State11;
typedef union {double aligned;unsigned size;} Header11;
#define LIMIT11 (5u*1024u*1024u)
static void *alloc11(void *ud,size_t n){
 State11 *s=ud;if(!n||n>LIMIT11-s->used||n+sizeof(Header11)>LIMIT11-s->used)return NULL;
 Header11 *p=malloc(sizeof(*p)+n);if(!p)return NULL;
 p->size=n+sizeof(*p);s->used+=p->size;return p+1;
}
static void drop11(void *ud,void *ptr){
 if(!ptr)return;State11 *s=ud;Header11 *p=(Header11*)ptr-1;s->used-=p->size;free(p);
}
static void *resize11(void *ud,void *ptr,size_t n){
 if(!n){drop11(ud,ptr);return NULL;}
 void *v=alloc11(ud,n);if(!v||!ptr)return v;
 size_t old=((Header11*)ptr)[-1].size-sizeof(Header11);
 memcpy(v,ptr,old<n?old:n);drop11(ud,ptr);return v;
}
int script11(const char *html,const char *base,char *out){
 *out=0;if(strlen(html)>196607||strlen(base)>499)return -1;
 State11 st={0};duk_context *d=duk_create_heap(alloc11,resize11,drop11,&st,NULL);
 if(!d)return -1;
 int r=-1;
 if(!duk_peval_string(d,engine11)){
 duk_push_string(d,html);duk_push_string(d,base);
 if(!duk_pcall(d,2)&&duk_is_string(d,-1)){
 duk_size_t n;const char *s=duk_get_lstring(d,-1,&n);
 if(n<500&&strlen(s)==n){
 if(*s=='!')r=s[1]=='e'?-2:s[1]=='u'?-3:0;
 else if(n){memcpy(out,s,n+1);r=1;}
 }
 }}
 duk_destroy_heap(d);return r;
}
