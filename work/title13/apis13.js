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
