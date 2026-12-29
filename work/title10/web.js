(function(html){
 var list=[],seen={},scripts=0,nodes={},text="",title="",inTitle=false,active=null;
 function clean(s){return s.replace(/&(?:amp|quot|apos|lt|gt|nbsp|#\d{1,5}|#x[0-9a-f]{1,4});/gi,function(x){
 var k=x.slice(1,-1).toLowerCase();
 if(k.charAt(0)==="#")return String.fromCharCode(parseInt(k.slice(k.charAt(1)==="x"?2:1),k.charAt(1)==="x"?16:10));
 return {amp:"&",quot:'"',apos:"'",lt:"<",gt:">",nbsp:" "}[k]
 }).replace(/[\s\x00-\x1f]+/g," ").trim()}
 function put(kind,url,name){
 if(!url||url.length>499||url[0]==="#"||/[\x00-\x20<>"'\\]/.test(url)||(/^[a-z][\w+.-]*:/i.test(url)&&url.indexOf("https://")!==0))return;
 url=url.split("#")[0];if(!url)return;
 if(/\.(?:mp4|m3u8)(?:\?|$)/.test(url))kind="v";
 else if(kind==="v")return;
 if(seen["$"+url]||list.length>=24)return;
 seen["$"+url]=true;
 var item=[kind,url,(name||"").slice(0,46)];list.push(item);return item;
 }
 function content(s){
 s=clean(s);if(!s)return;
 if(inTitle){title=s.slice(0,60);return}
 if(active&&!active[2])active[2]=s.slice(0,46);
 if(text.length<1600)text+=(text?" ":"")+s.slice(0,1600);
 }
 var token=/<(?:!--[\s\S]*?--|\/?[a-z][^>]{0,4096})>/ig,attr=/([^\s=<>"']+)\s*=\s*(?:"([^"]*)"|'([^']*)'|([^\s>]+))/g;
 var pos=0,m,part,tag,close,attrs,a,i=0;
 while((m=token.exec(html))&&++i<3500){
 content(html.slice(pos,m.index));pos=token.lastIndex;part=m[0];
 if(part.slice(0,4)==="<!--")continue;
 tag=part.match(/^<\/?([a-z0-9-]+)/i)[1].toLowerCase();close=part[1]==="/";
 if(tag==="title")inTitle=!close;
 if(tag==="a")active=null;
 if(close)continue;
 attrs=Object.create(null);attr.lastIndex=0;
 while((a=attr.exec(part)))attrs[a[1].toLowerCase()]=clean(a[2]||a[3]||a[4]||"");
 if(tag==="style"||tag==="script"){
 var end=new RegExp("</"+tag+"\\s*>","ig");end.lastIndex=pos;
 var z=end.exec(html);if(tag==="script")scripts++;
 if(!z){pos=html.length;break}
 token.lastIndex=pos=end.lastIndex;continue;
 }
 var name=attrs.title||attrs["aria-label"]||"";
 if(tag==="video"||tag==="source"){
 if(attrs.id)nodes["$"+attrs.id]=attrs;
 put("v",attrs.src||attrs["data-src"]||attrs["data-hls"],name)
 }
 if(tag==="iframe")put("f",attrs.src||attrs["data-src"],name);
 if(tag==="a")active=put("a",attrs.href,name);
 if(tag==="link"&&attrs.rel==="alternate"&&/json|mpegurl/i.test(attrs.type||""))put("f",attrs.href,name);
 }
 content(html.slice(pos));
 // Parse only literal DOM assignments. Never evaluate remote script.
 var expression=/document\.getElementById\s*\(\s*["']([\w:.-]+)["']\s*\)\s*\.\s*(?:src\s*=\s*|setAttribute\(\s*["']src["']\s*,\s*)(["'])([^"'\r\n]{1,499})\2\s*[);]/g;
 while((m=expression.exec(html)))if(nodes["$"+m[1]])put("v",m[3].replace(/\\\//g,"/"),"HTML5");
 return [title,text.slice(0,1600),scripts,list];
})
