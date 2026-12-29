(function(s){
 var best="",score=-1,steps=0;
 function accept(u,h){
  if(typeof u!=="string"||u.length>=500||/[\x00-\x20<>"']/.test(u)||!/\.(mp4|m3u8)([?#]|$)/i.test(u))return;
  if(/^[a-z]+:/i.test(u)&&u.indexOf("https://")!==0)return;
  h=parseInt(h,10)||0;
  var q=h>720?1:h?10+Math.min(h,480):5;
  if(q>score){score=q;best=u}
 }
 function read(o,d){
  if(!o||d>8||++steps>500)return;
  if(Array.isArray(o)){for(var i=0;i<o.length&&i<64;i++)read(o[i],d+1);return}
  if(typeof o!=="object"||o.drm||o.keySystem)return;
  accept(o.file||o.src||o.contentUrl||o.hlsUrl||o.streamUrl||o.playbackUrl,o.height||o.label);
  read(o.video,d+1);read(o.data,d+1);read(o.streams,d+1);read(o.sources,d+1);read(o.playlist,d+1);read(o["@graph"],d+1);
 }
 function data(t){try{read(JSON.parse(t),0)}catch(e){}}
 if(/^\s*[\[{]/.test(s))data(s);
 var re=/<script\b[^>]*type=["']application\/(?:ld\+)?json["'][^>]*>([\s\S]*?)<\/script>/ig,m;
 while((m=re.exec(s)))data(m[1]);
 re=/(?:jwplayer\s*\([^)]{0,150}\)\s*\.setup|videojs\s*\([^)]{0,100}\)\s*\.src)\s*\(\s*/g;
 for(var k=0;k<20&&(m=re.exec(s));k++){
 var t=s.slice(re.lastIndex,re.lastIndex+16384),depth=0,quote="";
 for(var j=0;j<t.length;j++){var c=t[j];
 if(quote){if(c==="\\")j++;else if(c===quote)quote="";continue}
 if(c==="'"||c==='"')quote=c;
 if(c==="{"||c==="[")depth++;
 if((c==="}"||c==="]")&&--depth===0){
 var a=t.slice(0,j+1);
 data(a.replace(/"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|([,{]\s*)(\w+)\s*:/g,function(x,b,key){
 return key?b+'"'+key+'":':x[0]==="'"?'"'+x.slice(1,-1).replace(/\\'/g,"'").replace(/"/g,'\\"')+'"':x
 }));break}
 }}
 re=/(?:\bhls\.loadSource\s*\(|\bvideo\.src\s*=)\s*(["'])([^"'\r\n]{1,499})\1\s*[);]/g;
 while((m=re.exec(s)))accept(m[2].replace(/\\\//g,"/"));
 var tags=/<(?:meta|link)\b[^>]{1,1536}>/ig;
 while((m=tags.exec(s))){
 var a=m[0],v;
 if(/\b(?:property|name|itemprop)\s*=\s*["'](?:og:video(?::(?:url|secure_url))?|contentUrl|twitter:player:stream)["']/i.test(a))
 v=/\bcontent\s*=\s*["']([^"']+)["']/i.exec(a);
 else if(/\bas\s*=\s*["']video["']/i.test(a)&&/\brel\s*=\s*["']preload["']/i.test(a))
 v=/\bhref\s*=\s*["']([^"']+)["']/i.exec(a);
 else continue;
 if(v)accept(v[1].replace(/&amp;/g,"&"));
 }
 var attr=/<(?:video|source)\b[^>]{1,2048}>/ig;
 while((m=attr.exec(s))){
 var src=/\s(?:src|data-src|data-hls|data-file)\s*=\s*["']([^"']+)["']/i.exec(m[0]);
 if(src)accept(src[1].replace(/&amp;/g,"&"));
 }
 var config=/(?:window\.)?(?:playerConfig|videoConfig|playerData)\s*=\s*(\{[^;]{1,8192}\})\s*;/g;
 while((m=config.exec(s)))data(m[1]);
 return best

})
