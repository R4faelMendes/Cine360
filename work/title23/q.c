#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "../quickjs-2025-09-13/quickjs.h"
#pragma GCC diagnostic pop
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#ifdef __powerpc__
extern void XeCryptRandom(void*,unsigned);
extern void KeQuerySystemTime(unsigned long long*);
size_t malloc_usable_size(void *p){return p?((unsigned*)p)[-4]:0;}
int gettimeofday(struct timeval *tv,void *zone){(void)zone;unsigned long long t;KeQuerySystemTime(&t);tv->tv_sec=t/10000000-11644473600LL;tv->tv_usec=t%10000000/10;return 0;}
struct tm *localtime_r(const time_t *t,struct tm *out){struct tm *v=gmtime(t);if(!v)return NULL;*out=*v;return out;}
#endif
static int timeout(JSRuntime *rt,void *p){(void)rt;return ++*(unsigned*)p>80;}
#ifdef DIAG12
void stage(unsigned n){char b[100];XeCryptRandom(b,n);}
int check12(void){
 stage(11);JSRuntime *r=JS_NewRuntime();if(!r)return 1;
 unsigned ticks=0;JS_SetMemoryLimit(r,8<<20);JS_SetMaxStackSize(r,256<<10);JS_SetInterruptHandler(r,timeout,&ticks);
 stage(12);JSContext *c=JS_NewContext(r);if(!c)return 2;
 stage(13);
 const char *a[]={"1+1","((n)=>n+1)(1)","(()=>{const video={};video.src=['demo','mp4'].join('.');return video.src==='demo.mp4'?2:0})()"};
 for(int i=0;i<3;i++){int n=0;JSValue v=JS_Eval(c,a[i],strlen(a[i]),"test",JS_EVAL_TYPE_GLOBAL);if(JS_IsException(v)||JS_ToInt32(c,&n,v)||n!=2)return 3+i;JS_FreeValue(c,v);stage(14+i);}
 JS_FreeContext(c);JS_FreeRuntime(r);stage(17);return 0;
}

#endif
static const char dom12[]=
#include "dom13.inc"
;
#include "bridge13.h"
int run12(const char *html,const char *url,const char *module,char *out){
 *out=0;
 JSRuntime *r=JS_NewRuntime();if(!r)return -1;
 unsigned ticks=0;JS_SetMemoryLimit(r,12<<20);JS_SetMaxStackSize(r,256<<10);JS_SetInterruptHandler(r,timeout,&ticks);
 JSContext *c=JS_NewContext(r);int rc=-1;
 if(!c){JS_FreeRuntime(r);return -1;}
 Session13 session={url,0,0};JS_SetContextOpaque(c,&session);
 JSValue g=JS_GetGlobalObject(c);
 if(JS_SetPropertyStr(c,g,"__get13",JS_NewCFunction(c,get13,"get13",1))<0||JS_SetPropertyStr(c,g,"__push13",JS_NewCFunction(c,push13,"push13",1))<0){JS_FreeValue(c,g);goto end;}
 if(JS_SetPropertyStr(c,g,"inputHTML",JS_NewString(c,html))<0||JS_SetPropertyStr(c,g,"inputURL",JS_NewString(c,url))<0){JS_FreeValue(c,g);goto end;}
 JS_FreeValue(c,g);
 JSValue p=JS_Eval(c,dom12,sizeof dom12-1,"browser.js",JS_EVAL_TYPE_GLOBAL);
 if(JS_IsException(p))goto end;
 JS_FreeValue(c,p);
 JSContext *job=NULL;
 for(int i=0;i<96&&JS_IsJobPending(r);i++)if(JS_ExecutePendingJob(r,&job)<0)goto end;
 if(module){
 p=JS_Eval(c,module,strlen(module),"player.mjs",JS_EVAL_TYPE_MODULE);
 if(JS_IsException(p)){rc=-5;goto end;}
 for(int i=0;i<96&&JS_IsJobPending(r);i++)if(JS_ExecutePendingJob(r,&job)<0){JS_FreeValue(c,p);rc=-5;goto end;}
 int fail=JS_PromiseState(c,p)==JS_PROMISE_REJECTED;
 JS_FreeValue(c,p);if(fail){rc=-5;goto end;}
 }
 const char *get="__cineRead()";
 p=JS_Eval(c,get,strlen(get),"result",JS_EVAL_TYPE_GLOBAL);
 if(JS_IsString(p)){
 size_t n=0;const char *s=JS_ToCStringLen(c,&n,p);
 if(s&&n&&n<500&&strlen(s)==n){
 if(*s=='!')rc=s[1]=='e'?-2:s[1]=='u'?-3:0;
 else if(*s=='@'){if(!module){memcpy(out,s+1,n);rc=2;}else rc=0;}
 else{memcpy(out,s,n+1);rc=1;}
 }
 if(s)JS_FreeCString(c,s);
 }
 JS_FreeValue(c,p);
end:
 JS_FreeContext(c);JS_FreeRuntime(r);return rc;
}
int script11(const char *html,const char *url,char *out){return run12(html,url,NULL,out);}
