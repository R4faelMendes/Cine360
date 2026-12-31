// Small adapter for the subset of pthreads used by FFmpeg's frame decoder.
// XDK-compatible exports and opaque critical section layout per XSDK kernel.h.
#include <pthread.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
typedef unsigned U;
typedef struct {U opaque[7];} Critical34;
extern int ExCreateThread(U*,U,U*,void*,void*,void*,U);
extern void ExTerminateThread(U);
extern int NtWaitForSingleObjectEx(U,U,U,const int64_t*);
extern int NtCreateSemaphore(U*,const void*,int,int);
extern int NtReleaseSemaphore(U,int,int*);
extern int NtClose(U);
extern void RtlInitializeCriticalSection(Critical34*);
extern void RtlEnterCriticalSection(Critical34*);
extern void RtlLeaveCriticalSection(Critical34*);
extern void KeDelayExecutionThread(int,int,long long*);
static void yield34(void){long long t=-1000;KeDelayExecutionThread(0,0,&t);}
typedef struct {U handle;void *(*fn)(void *);void *arg,*value;} Task34;
static void startup34(U (*fn)(void*),void *arg){ExTerminateThread(fn(arg));}
static U run34(void *v){Task34 *job=v;job->value=job->fn(job->arg);return 0;}
int pthread_create(pthread_t *out,const pthread_attr_t *attr,void *(*fn)(void*),void *arg){
 (void)attr;Task34 *job=calloc(1,sizeof *job);if(!job)return EAGAIN;
 job->fn=fn;job->arg=arg;
 static U seq;
 // Leave hardware thread 2 for scanout. Spread decode jobs across all three cores.
 static const U masks[]={1,8,16,2,32};
 U flags=masks[__atomic_fetch_add(&seq,1,__ATOMIC_RELAXED)%5]<<24,id=0;
 int r=ExCreateThread(&job->handle,1024*1024,&id,(void*)startup34,(void*)run34,job,flags);
 if(r<0)r=ExCreateThread(&job->handle,1024*1024,&id,(void*)startup34,(void*)run34,job,0);
 if(r<0||!job->handle){free(job);return EAGAIN;}
 *out=(pthread_t)job;return 0;
}
int pthread_join(pthread_t thread,void **result){
 Task34 *job=(Task34*)thread;if(!job)return ESRCH;
 if(NtWaitForSingleObjectEx(job->handle,0,0,NULL))return EINVAL;
 if(result)*result=job->value;
 NtClose(job->handle);free(job);return 0;
}
int pthread_once(pthread_once_t *once,void (*fn)(void)){
 int expect=0;
 if(__atomic_compare_exchange_n(once,&expect,1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){
  fn();__atomic_store_n(once,2,__ATOMIC_RELEASE);
 }else while(__atomic_load_n(once,__ATOMIC_ACQUIRE)!=2)yield34();
 return 0;
}
typedef Critical34 *Ptr34 __attribute__((may_alias));
static Critical34 *get34(pthread_mutex_t *m){
 Ptr34 *ref=(Ptr34*)m;
 Critical34 *ptr=__atomic_load_n(ref,__ATOMIC_ACQUIRE);
 if(!ptr){
  Critical34 *fresh=calloc(1,sizeof *fresh);if(!fresh)return NULL;
  RtlInitializeCriticalSection(fresh);
  if(__atomic_compare_exchange_n(ref,&ptr,fresh,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return fresh;
  free(fresh);
 }
 return ptr;
}
int pthread_mutex_init(pthread_mutex_t *m,const pthread_mutexattr_t *attr){
 (void)attr;memset(m,0,sizeof *m);return get34(m)?0:ENOMEM;
}
int pthread_mutex_destroy(pthread_mutex_t *m){
 free(__atomic_exchange_n((Ptr34*)m,NULL,__ATOMIC_ACQ_REL));return 0;
}
int pthread_mutex_lock(pthread_mutex_t *m){
 Critical34 *ptr=get34(m);if(!ptr)return ENOMEM;
 RtlEnterCriticalSection(ptr);return 0;
}
int pthread_mutex_unlock(pthread_mutex_t *m){
 Critical34 *ptr=__atomic_load_n((Ptr34*)m,__ATOMIC_ACQUIRE);
 if(!ptr)return EINVAL;
 RtlLeaveCriticalSection(ptr);return 0;
}
// Each waiter owns its semaphore until woken. A notification belongs to a
// specific waiter even when it arrives before NtWaitForSingleObjectEx.
typedef struct Wait34 {struct Wait34 *next; U handle,signaled;} Wait34;
typedef struct __attribute__((may_alias)) {U lock;Wait34 *first;} Cond34;
_Static_assert(sizeof(Cond34)<=sizeof(pthread_cond_t),"cond storage");
typedef struct {U busy,handle;} Lease34;
static Lease34 leases[24];
static Lease34 *take34(void){
 for(U i=0;i<24;i++){
  Lease34 *s=leases+i;U freeSlot=0;
  if(!__atomic_compare_exchange_n(&s->busy,&freeSlot,1,0,__ATOMIC_ACQUIRE,__ATOMIC_RELAXED))continue;
  if(!s->handle&&NtCreateSemaphore(&s->handle,NULL,0,1)<0){
   s->handle=0;__atomic_store_n(&s->busy,0,__ATOMIC_RELEASE);return NULL;
  }
  return s;
 }
 return NULL;
}
void releaseEvents34(void){
 for(U i=0;i<24;i++)if(!leases[i].busy&&leases[i].handle){
  NtClose(leases[i].handle);leases[i].handle=0;
 }
}
static void enter34(Cond34 *c){
 while(__atomic_exchange_n(&c->lock,1,__ATOMIC_ACQUIRE))yield34();
}
static void leave34(Cond34 *c){__atomic_store_n(&c->lock,0,__ATOMIC_RELEASE);}
int pthread_cond_init(pthread_cond_t *cond,const pthread_condattr_t *attr){
 (void)attr;memset(cond,0,sizeof *cond);return 0;
}
int pthread_cond_destroy(pthread_cond_t *cond){return ((Cond34*)cond)->first?EBUSY:0;}
int pthread_cond_wait(pthread_cond_t *cond,pthread_mutex_t *m){
 Cond34 *c=(Cond34*)cond;Lease34 *lease=take34();
 Wait34 w={NULL,lease?lease->handle:0,0};
 enter34(c);w.next=c->first;c->first=&w;leave34(c);
 pthread_mutex_unlock(m);
 if(w.handle){
  const int64_t timeout=-10000000;
  while(!__atomic_load_n(&w.signaled,__ATOMIC_ACQUIRE)){
   if(NtWaitForSingleObjectEx(w.handle,0,0,&timeout)!=0)yield34();
  }
 }else while(!__atomic_load_n(&w.signaled,__ATOMIC_ACQUIRE))yield34();
 // The waker may still be returning from the kernel with this stack address.
 enter34(c);leave34(c);
 if(lease)__atomic_store_n(&lease->busy,0,__ATOMIC_RELEASE);
 return pthread_mutex_lock(m);
}
static int wake34(Cond34 *c,int all){
 enter34(c);
 while(c->first){
  Wait34 *w=c->first;c->first=w->next;
  __atomic_store_n(&w->signaled,1,__ATOMIC_RELEASE);
  if(w->handle)NtReleaseSemaphore(w->handle,1,NULL);
  if(!all)break;
 }
 leave34(c);return 0;
}
int pthread_cond_signal(pthread_cond_t *cond){return wake34((Cond34*)cond,0);}
int pthread_cond_broadcast(pthread_cond_t *cond){return wake34((Cond34*)cond,1);}
