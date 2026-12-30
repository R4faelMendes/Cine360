static const char test13[]="<video id='v'></video><script>$(document).ready(async function(){"
"let m=new MediaSource();m.addEventListener('sourceopen',async function(){"
"let b=m.addSourceBuffer('video/mp2t');let u='/one.ts';"
"if(location.hostname!=='fixture.invalid'){let p='" WEBTEST "';let s=await (await fetch(p)).text();"
"let line=s.split(/\\r?\\n/).find(v=>v&&v[0]!=='#');u=new URL(line,p).href;}"
"b.addEventListener('updateend',()=>m.endOfStream());b.appendBuffer(await (await fetch(u)).arrayBuffer());"
"});$('#v').attr('src',URL.createObjectURL(m));});</script>";
static int teststream13(int offline){
 char out[512];used13=0;
 int r=script11(test13,offline?"https://fixture.invalid/":"https://devstreaming-cdn.apple.com/",out);
 return r>=0&&valid13();
}
