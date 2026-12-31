(function(html,base){
"use strict";
var w=Function("return this")(),all=[],scripts=[],media="",jobs=[],clock=0,serial=0,tasks=[],errors=0;
function use(s){
 if(!media&&typeof s==="string"&&s.length<500&&/\.(?:mp4|m3u8)(?:\?|$)/.test(s))media=s;
}
function schedule(fn){if(jobs.length<80)jobs.push(fn)}
function Promise11(executor){
 var self=this,done=false,value,pending=[],bad=false;
 function finish(x,failed){
  if(done)return;
  if(!failed&&x&&typeof x.then==="function"){x.then(ok,fail);return}
  done=true;bad=failed;value=x;pending.forEach(schedule);
 }
 function ok(x){if(x===self)return fail(TypeError());finish(x,false)}
 function fail(x){finish(x,true)}
 self.then=function(f,g){return new Promise11(function(resolve,reject){
  function call(){try{var cb=bad?g:f;if(typeof cb==="function")resolve(cb(value));else (bad?reject:resolve)(value)}catch(e){reject(e)}}
  if(done)schedule(call);else pending.push(call);
 })};
 self.catch=function(cb){return self.then(null,cb)};
 try{executor(ok,fail)}catch(e){fail(e)}
}
Promise11.resolve=function(x){return new Promise11(function(ok){ok(x)})};
Promise11.reject=function(x){return new Promise11(function(_,fail){fail(x)})};
Promise11.all=function(xs){return new Promise11(function(ok,fail){
 var n=xs.length,values=[];if(!n)ok(values);
 xs.forEach(function(x,i){Promise11.resolve(x).then(function(v){values[i]=v;if(!--n)ok(values)},fail)})
})};
function events(x){
 var h=Object.create(null);
 x.addEventListener=function(k,f){(h[k]||(h[k]=[])).push(f)};
 x.removeEventListener=function(k,f){h[k]=(h[k]||[]).filter(function(v){return v!==f})};
 x.dispatchEvent=function(e){(h[e.type]||[]).concat([x["on"+e.type]]).forEach(function(f){if(typeof f==="function")try{f.call(x,e)}catch(e){errors++}});return true};return x
}
function fits(el,s){return s[0]==="#"?el.id===s.slice(1):s[0]==="."?(el.attributes.class||"").split(/\s+/).indexOf(s.slice(1))>=0:el.tagName===s.toUpperCase()}
function element(tag){
 var x=events({tagName:tag.toUpperCase(),style:{},id:"",children:[],attributes:Object.create(null),dataset:Object.create(null),textContent:""});
 x.getAttribute=function(k){return k in x.attributes?x.attributes[k]:null};
 x.setAttribute=function(k,v){x.attributes[k]=String(v);if(k==="src"||k==="id")x[k]=String(v);
 if(k.slice(0,5)==="data-")x.dataset[k.slice(5).replace(/-([a-z])/g,function(_,l){return l.toUpperCase()})]=String(v)};
 Object.defineProperty(x,"src",{get:function(){return x.attributes.src||""},set:function(v){x.attributes.src=String(v);if(x.tagName==="VIDEO"||x.tagName==="SOURCE")use(String(v))}});
 x.appendChild=function(child){x.children.push(child);if(all.indexOf(child)<0)all.push(child);child.parentNode=x;return child};
 x.querySelector=function(s){return x.children.filter(function(c){return fits(c,s)})[0]||null};
 x.load=function(){use(x.src)};x.play=function(){x.load();return Promise11.resolve()};x.pause=function(){};
 x.canPlayType=function(t){return /mp4|mpegurl/i.test(t)?"maybe":""};return x
}
function storage(){var m=Object.create(null);return {getItem:function(k){return k in m?m[k]:null},setItem:function(k,v){m[k]=String(v)},removeItem:function(k){delete m[k]},clear:function(){m=Object.create(null)}}}
var d=events({body:element("body"),head:element("head"),readyState:"loading",URL:base,createElement:element});
d.querySelectorAll=function(s){return all.filter(function(x){return fits(x,s)})};
d.querySelector=function(s){return d.querySelectorAll(s)[0]||null};
d.getElementById=function(id){return d.querySelector("#"+id)};
d.getElementsByTagName=d.querySelectorAll;
var re=/<(video|source|div|span|script|button|input)\b([^>]{0,2048})>/ig,m;
while(all.length<256&&(m=re.exec(html))){
 var el=d.body.appendChild(element(m[1])),a,attr=/([\w:-]+)\s*=\s*(?:"([^"]*)"|'([^']*)'|([^\s>]+))/g;
 while((a=attr.exec(m[2])))el.setAttribute(a[1].toLowerCase(),a[2]||a[3]||a[4]||"");
 if(el.tagName==="SCRIPT"){
 var j=html.indexOf("</script>",re.lastIndex);if(j<0)break;
 el.textContent=html.slice(re.lastIndex,j);re.lastIndex=j+9;
 if(!el.src&&/^(?:text\/javascript|application\/javascript|)$/i.test(el.attributes.type||""))scripts.push(el.textContent)
 }}
var loc={href:base,protocol:"https:",origin:base.split("/").slice(0,3).join("/"),hostname:base.split("/")[2],pathname:"/"+base.split("/").slice(3).join("/").split("?")[0]};
events(w);w.window=w.self=w;w.location=d.location=loc;w.document=d;w.Promise=Promise11;
w.navigator={userAgent:"Cine360/0.11",language:"pt-BR"};w.localStorage=storage();w.sessionStorage=storage();
w.console={log:function(){},warn:function(){},error:function(){}};
w.setTimeout=function(f,ms){if(tasks.length>=32||typeof f!=="function")return 0;tasks.push({fn:f,at:clock+(Number(ms)||0),id:++serial});return serial};
w.clearTimeout=function(n){tasks=tasks.filter(function(t){return t.id!==n})};
w.queueMicrotask=schedule;
function drain(){for(var k=0;jobs.length&&k<80;k++)try{jobs.shift()()}catch(e){errors++}}
var run=eval;
delete w.Duktape;
for(var i=0;i<scripts.length&&i<24;i++){
 if(scripts[i].length>49152)continue;
 try{run(scripts[i])}catch(e){errors++}drain()
}
d.readyState="interactive";d.dispatchEvent({type:"DOMContentLoaded"});w.dispatchEvent({type:"DOMContentLoaded"});drain();
d.readyState="complete";w.dispatchEvent({type:"load"});drain();
for(i=0;tasks.length&&i<32&&!media;i++){
 tasks.sort(function(a,b){return a.at-b.at});var t=tasks.shift();clock=t.at;
 try{t.fn()}catch(e){errors++}drain()
}
return media||(!scripts.length?"!empty":errors?"!unsupported":"!none");
})
