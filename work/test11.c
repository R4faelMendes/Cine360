#include <stdio.h>
#include <string.h>
int script11(const char*,const char*,char*);
int cine_timeout(void *p){return ++*(unsigned*)p>32;}
int main(void){
 char out[512];
 const char *docs[]={
 "<video id='v' data-path='x'></video><script>document.addEventListener('DOMContentLoaded',function(){var v=document.querySelector('#v'); Promise.resolve(v.dataset.path).then(function(n){v.src='/'+n+'.mp4'})})</script>",
 "<script>setTimeout(function(){var e=document.createElement('video');document.body.appendChild(e);e.setAttribute('src','/test.m3u8')},1)</script>",
 "<script>while(1){}</script>",
 "<p>Loading</p>",
 "<script>localStorage.setItem('a','/m');var v=document.createElement('video');window.onload=function(){v.src=localStorage.getItem('a')+'.mp4'}</script>",
 "<script>var e=document.createElement('video'); if(localStorage.getItem('a')===null)e.src='/isolated.mp4';</script>",
 "<script src='/app.js'></script>"};
 const char *expect[]={"/x.mp4","/test.m3u8","","","/m.mp4","/isolated.mp4",""};
 for(int i=0;i<7;i++){
 int r=script11(docs[i],"https://example.org/",out);printf("%d r=%d %s\n",i,r,out);
 if(strcmp(out,expect[i])||(i==2&&r>=0))return 10+i;
 }
 return 0;
}
