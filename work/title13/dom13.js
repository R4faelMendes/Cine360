(async function(html,base){
"use strict";
var dep="";var w=Function("return this")(),all=[],scripts=[],media="",jobs=[],clock=0,serial=0,tasks=[],errors=0;
function use(s){
 if(!media&&typeof s==="string"&&s.length<500&&/\.(?:mp4|m3u8)(?:\?|$)/.test(s))media=s;
}
function schedule(fn){if(jobs.length<80)jobs.push(fn)}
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
 Object.defineProperty(x,"src",{get:function(){return x.attributes.src||""},set:function(v){x.attributes.src=String(v);if(x.tagName==="VIDEO"||x.tagName==="SOURCE"){use(String(v));bind13(String(v))}}});
 x.appendChild=function(child){if(child.tagName==="LINK"&&child.rel==="stylesheet")Promise.resolve().then(()=>child.dispatchEvent({type:"error"}));if(child.tagName==="SCRIPT"&&child.src)dep=child.src;x.children.push(child);if(all.indexOf(child)<0)all.push(child);child.parentNode=x;return child};
 x.querySelector=function(s){return x.children.filter(function(c){return fits(c,s)})[0]||null};
 x.load=function(){use(x.src)};x.play=function(){x.load();return Promise.resolve()};x.pause=function(){};
 x.canPlayType=function(t){return /mp4|mpegurl/i.test(t)?"maybe":""};return x
}
function storage(){var m=Object.create(null);return {getItem:function(k){return k in m?m[k]:null},setItem:function(k,v){m[k]=String(v)},removeItem:function(k){delete m[k]},clear:function(){m=Object.create(null)}}}
var d=events({body:element("body"),head:element("head"),readyState:"loading",URL:base,createElement:element});
d.querySelectorAll=function(s){return all.filter(function(x){return fits(x,s)})};
d.querySelector=function(s){return d.querySelectorAll(s)[0]||null};
d.getElementById=function(id){return d.querySelector("#"+id)};
d.getElementsByTagName=d.querySelectorAll;
const getBytes=w.__get13,pushBytes=w.__push13;
delete w.__get13;delete w.__push13;
class AbortController13{
 constructor(){this.signal=events({aborted:false})}
 abort(){this.signal.aborted=true;this.signal.dispatchEvent({type:"abort"})}
}
w.AbortController=AbortController13;
w.fetch=async function(url,options={}){
 if(options.signal?.aborted||String(options.method||"GET").toUpperCase()!=="GET"||options.body)throw TypeError("GET only");
 let b=getBytes(String(url));if(b===null)throw TypeError("fetch failed");
 const status=typeof b==="number"?b:200;
 if(status!==200)b=new ArrayBuffer(0);
 let consume=()=>{if(!b)throw TypeError("already read");let n=b;b=null;return n};
 const text=async()=>{let v=new Uint8Array(consume()),s="";
 if(v.length>524288)throw RangeError("text");
 for(let i=0;i<v.length;i+=2048)s+=String.fromCharCode.apply(null,v.subarray(i,i+2048));
 try{return decodeURIComponent(escape(s))}catch(e){return s}};
 return {ok:status===200,status,url:String(url),arrayBuffer:async()=>consume(),text,json:async()=>JSON.parse(await text())}
};
class Source13{
 constructor(){events(this);this.readyState="closed";this.sourceBuffers=[]}
 static isTypeSupported(type){return /^video\/mp2t(?:;|$)/i.test(type)&&!/(hev1|hvc1|av01|vp09)/i.test(type)}
 addSourceBuffer(type){
 if(this.readyState!=="open"||this.sourceBuffers.length||!Source13.isTypeSupported(type))throw TypeError("MPEG-TS only");
 let b=events({updating:false,appendBuffer:v=>{
 if(b.updating||this.readyState!=="open")throw Error("busy");
 let data=ArrayBuffer.isView(v)?v.buffer.slice(v.byteOffset,v.byteOffset+v.byteLength):v;
 if(!pushBytes(data))throw RangeError("buffer");
 b.updating=true;Promise.resolve().then(()=>{b.updating=false;b.dispatchEvent({type:"update"});b.dispatchEvent({type:"updateend"})})
 }});
 this.sourceBuffers.push(b);return b
 }
 endOfStream(){this.readyState="ended";this.dispatchEvent({type:"sourceended"})}
}
w.MediaSource=Source13;
const blobs=new Map();
w.URL=class URL{
 constructor(href,root=base){this.href=/^https:\/\//.test(href)?href:href.startsWith("/")?loc.origin+href:root.slice(0,root.lastIndexOf("/")+1)+href}
 toString(){return this.href}
 static createObjectURL(m){if(!(m instanceof Source13))throw TypeError();let u="blob:cine/"+(++serial);blobs.set(u,m);return u}
 static revokeObjectURL(u){blobs.delete(u)}
};
function bind13(u){let m=blobs.get(u);if(m&&m.readyState==="closed")Promise.resolve().then(()=>{m.readyState="open";m.dispatchEvent({type:"sourceopen"})})}
function jq(s){
 if(typeof s==="function"){if(d.readyState==="loading")d.addEventListener("DOMContentLoaded",s);else s(jq);return jq(d)}
 let a=typeof s==="string"?(/^<\w+[\s/>]/.test(s)?[element(s.match(/\w+/)[0])]:d.querySelectorAll(s)):s?[s]:[];
 return Object.assign(a,jq.fn)
}
jq.fn={
 each(fn){for(let i=0;i<this.length;i++)if(fn.call(this[i],i,this[i])===false)break;return this},
 attr(k,v){return v===undefined?this[0]?.getAttribute(k):this.each(function(){this.setAttribute(k,v)})},
 prop(k,v){return v===undefined?this[0]?.[k]:this.each(function(){this[k]=v})},
 data(k,v){return this.attr("data-"+k,v)},text(v){return this.prop("textContent",v)},html(v){return this.prop("innerHTML",v)},
 on(k,f){return this.each(function(){this.addEventListener(k,f)})},ready(f){jq(f);return this},
 get(i){return this[i]},first(){return jq(this[0])},append(node){return this.each(function(){this.appendChild(node[0]||node)})}
};
jq.getJSON=(url,cb)=>w.fetch(url).then(r=>r.json()).then(v=>{if(cb)cb(v);return v});
jq.get=(url,cb)=>w.fetch(url).then(r=>r.text()).then(v=>{if(cb)cb(v);return v});
w.$=w.jQuery=jq;

var re=/<(video|source|div|span|script|button|input)\b([^>]{0,2048})>/ig,m;
while(all.length<256&&(m=re.exec(html))){
 var el=d.body.appendChild(element(m[1])),a,attr=/([\w:-]+)\s*=\s*(?:"([^"]*)"|'([^']*)'|([^\s>]+))/g;
 while((a=attr.exec(m[2])))el.setAttribute(a[1].toLowerCase(),a[2]||a[3]||a[4]||"");
 if(el.tagName==="SCRIPT"){
 var j=html.indexOf("</script>",re.lastIndex);if(j<0)break;
 el.textContent=html.slice(re.lastIndex,j);re.lastIndex=j+9;
 if(el.src&&el.attributes.type==="module")dep=el.src;
 if(!el.src&&/^(?:text\/javascript|application\/javascript|)$/i.test(el.attributes.type||""))scripts.push(el.textContent)
 }}
var loc={href:base,protocol:"https:",origin:base.split("/").slice(0,3).join("/"),hostname:base.split("/")[2],pathname:"/"+base.split("/").slice(3).join("/").split("?")[0]};
events(w);w.window=w.self=w;w.location=d.location=loc;w.document=d;
w.navigator={userAgent:"Cine360/0.13",language:"pt-BR"};w.localStorage=storage();w.sessionStorage=storage();
w.console={log:function(){},warn:function(){},error:function(){}};
w.setTimeout=function(f,ms){if(tasks.length>=32||typeof f!=="function")return 0;tasks.push({fn:f,at:clock+(Number(ms)||0),id:++serial});return serial};
w.clearTimeout=function(n){tasks=tasks.filter(function(t){return t.id!==n})};
w.queueMicrotask=schedule;
function drain(){for(var k=0;jobs.length&&k<80;k++)try{jobs.shift()()}catch(e){errors++}}
var run=eval;
delete w.Duktape;
for(var i=0;i<scripts.length&&i<24;i++){
 if(scripts[i].length>49152)continue;
 try{run(scripts[i])}catch(e){errors++}await Promise.resolve();drain()
}
d.readyState="interactive";d.dispatchEvent({type:"DOMContentLoaded"});w.dispatchEvent({type:"DOMContentLoaded"});await Promise.resolve();drain();
d.readyState="complete";w.dispatchEvent({type:"load"});await Promise.resolve();drain();
for(i=0;tasks.length&&i<32&&!media;i++){
 tasks.sort(function(a,b){return a.at-b.at});var t=tasks.shift();clock=t.at;
 try{t.fn()}catch(e){errors++}await Promise.resolve();drain()
}
w.__cineRead=()=>media||(dep?"@"+dep:"")||(!scripts.length?"!empty":errors?"!unsupported":"!none");
})(inputHTML,inputURL)
