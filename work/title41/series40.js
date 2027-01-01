// Public listings, HTML player metadata and response headers. No videos saved.
const fs=require('node:fs'),https=require('node:https'),path=require('node:path'),{setTimeout:sleep}=require('node:timers/promises');
const dir=process.argv[2],root='https://www.camara.leg.br';
const valid=(s,rx)=>s&&rx.test(s)&&!s.includes('..')&&s.length<460;
const clean=s=>s.replace(/&#(x[\da-f]+|\d+);/ig,(_,n)=>String.fromCodePoint(n.startsWith('x')?parseInt(n.slice(1),16):Number(n))).replace(/&quot;/g,'"').replace(/&amp;/g,'&').replace(/&nbsp;|\s+/g,' ').trim();
const headers={'User-Agent':'Cine360/0.40','Accept-Encoding':'identity'};
async function page(url){
 await sleep(540);
 const r=await fetch(url,{headers,signal:AbortSignal.timeout(12000)});
 if(!r.ok||!r.url.startsWith(root+'/tv/')||!r.headers.get('content-type')?.includes('text/html'))throw Error('HTTP '+r.status);
 return r.text();
}
function range(url){
 return new Promise((ok,fail)=>{
  const q=https.get(url,{headers:{...headers,Range:'bytes=0-1'},signal:AbortSignal.timeout(12000)},r=>{
   const total=Number((r.headers['content-range']||'').match(/^bytes 0-1\/(\d+)$/i)?.[1]);
   r.destroy();
   if(r.statusCode==206&&r.headers['content-type']?.startsWith('video/mp4')&&total>4096&&total<2147483648)ok(total);
   else fail(Error('Range '+r.statusCode));
  });
  q.on('error',fail);
 });
}
async function collect(){
 fs.mkdirSync(dir,{recursive:true});let count=0,missing=0,rows=[];
 for(const group of [1133950,1132509,1277487,1277479,1277526,1277529,1133929,148,921213,1023110,900427]){
 let ordinal=0,total=1;
 for(let i=1;i<=Math.min(8,Math.ceil(total/20));i++){
  const list=await page(root+'/tv/todas-edicoes?pagina='+i+'&id='+group);
  total=Number(list.match(/a \d+ de (\d+)/)?.[1]||1);
  let n=0;
  for(const a of list.matchAll(/<article class="g-chamada">([\s\S]*?)<\/article>/g)){
   const t=a[1].match(/href="(https:\/\/www\.camara\.leg\.br\/tv\/[\w-]+\/(\d+)-[\w-]+\/?)" class="g-chamada__titulo-link">([^<]+)/);
   if(!t)continue;n++;ordinal++;
   const id=t[2],file=path.join(dir,id+'.json');
   try{
    if(!fs.existsSync(file)){
     const s=await page(t[1]);
     const x=s.match(/<source src="([^"]+\.mp4)" type='video\/mp4;codecs="avc1\.[\da-f]+,\s*mp4a\.40\.2"/i);
     if(!x)throw Error('format');
     const media=new URL(clean(x[1]));
     if(!/^https:\/\/imagem\.camara\.(leg|gov)\.br\/internet\/midias\/tv\//i.test(media.href))throw Error('origin');
     media.hostname='imagem.camara.leg.br';
     if(!valid(media.href,/^https:\/\/imagem\.camara\.leg\.br\/internet\/midias\/tv\/[^?#]+\.mp4$/i))throw Error('path');
     const poster=a[1].match(/<img [^>]*src="([^"]+)"/)?.[1];
     const art=valid(poster,/^https:\/\/www\.camara\.leg\.br\/imagens-radio\/[\w\/-]+\.jpg$/)?poster:'';
     const title=clean(t[3]).replace(/^Documentário\s*\|\s*/i,'');
     const year=a[1].match(/data">\d\d\/\d\d\/(\d{4})/)?.[1]||'';
     const size=await range(media.href);
     fs.writeFileSync(file,JSON.stringify({id,title,year,art,media:media.href,size,page:t[1],group,episode:total-ordinal+1}));
    }
    const entry=JSON.parse(fs.readFileSync(file));
    rows.push(entry);count++;
   }catch(e){console.log(id,e.message);missing++;if(/HTTP (429|403)|Range (429|403)/.test(e.message))throw e;}
  }
  console.log('page',i,n,count,missing);
  if(!n)break;
 }
 }
 console.log({count,missing});
}
if(require.main===module)collect().catch(e=>{console.error(e);process.exitCode=1;});
