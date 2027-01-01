// Public HTML listing pages only. Never run site JS or retain player data.
const fs=require('node:fs'),path=require('node:path'),{setTimeout:wait}=require('node:timers/promises');
const root=process.argv[2];
const pob='https://www.pobreflixtv.poker',net='https://netmirror.ltd';
function clean(s){
 return s.replace(/&#(x[\da-f]+|\d+);/gi,(_,v)=>String.fromCodePoint(Math.min(1114111,v[0]=='x'?parseInt(v.slice(1),16):Number(v))))
  .replace(/&amp;/g,'&').replace(/&quot;/g,'"').replace(/&apos;/g,"'").replace(/&nbsp;/g,' ').replace(/\s+/g,' ').trim();
}
function parsePage(s,source){
 const rows=[];
 for(const m of s.matchAll(/<a\b([^>]+)>([\s\S]*?)<\/a>/gi)){
  const attr=name=>clean(m[1].match(new RegExp('\\b'+name+'=["\']([^"\']+)'))?.[1]||'');
  const href=attr('href'),block=m[2];
  if(source=='p'){
   const parts=href.match(/^https:\/\/www\.pobreflixtv\.poker\/(filmes|series)\/online\/([^/?#]+)-(\d+)\/$/);
   if(!parts)continue;
   const title=clean(block.match(/<h3[^>]*>([^<]+)/i)?.[1]||attr('title').replace(/^Assistir /,''));
   if(!title)continue;
   const art=block.match(/image\.tmdb\.org\/t\/p\/[^/]+(\/[\w-]+\.jpg)/i)?.[1]||'';
   rows.push(['p',+(parts[1]=='series'),parts[3],title,block.match(/<p>(\d{4})<\/p>/)?.[1]||'',art,href.slice(pob.length)]);
  }else{
   const id=attr('data-id'),title=attr('data-title'),type=attr('data-type');
   if(!/^\d{1,24}$/.test(id)||!title||!['movie','tv'].includes(type)||!href.startsWith('/title/'))continue;
   const art=attr('data-poster').match(/(?:image\.tmdb\.org\/t\/p|\/img\/tmdb)\/[\w]+(\/[\w-]+\.jpg)/i)?.[1]||'';
   rows.push(['n',+(type=='tv'),id,title,attr('data-year'),art,href.split('?')[0]]);
  }
 }
 return rows;
}
module.exports={parsePage};
async function fetchPage(url){
 await wait(360);
 const r=await fetch(url,{redirect:'error',headers:{'User-Agent':'Cine360/0.38'},signal:AbortSignal.timeout(15000)});
 if(!r.ok)throw Error('HTTP '+r.status);
 if(!/xml|html/.test(r.headers.get('content-type')||''))throw Error('expected metadata');
 return r.text();
}
async function collect(site){
 const cache=path.join(root,site);fs.mkdirSync(cache,{recursive:true});
 const seen=new Set();let done=0,miss=0;
 async function visit(key,url){
  const file=path.join(cache,key+'.json');let result;
  try{
   if(fs.existsSync(file))result=JSON.parse(fs.readFileSync(file));
   else{
    const s=await fetchPage(url),rows=parsePage(s,site);
    if(!rows.length)throw Error('empty list');
    const pages=Number(s.match(/rel=["']last["'][^>]*\/page\/(\d+)\//)?.[1]||1);
    result={pages,rows};fs.writeFileSync(file,JSON.stringify(result));
   }
   result.rows.forEach(x=>seen.add(x[2]));done++;
   if(done%25==0||done==1)console.log(site,{done,titles:seen.size});
  }catch(e){
   console.log(key,e.message);
   if(++miss>=8||/403|429/.test(e.message)||!done)throw e;
  }
  return result?.pages||1;
 }
 if(site=='p'){
  for(const cat of ['filmes','series']){
   const url=pob+'/'+cat+'/';
   const pages=await visit(cat+'-1',url);
   for(let n=2;n<=Math.min(500,pages);n++)await visit(cat+'-'+n,url+'page/'+n+'/');
  }
 }else{
  const sitemap=await fetchPage(net+'/sitemap.xml');
  await visit('home',net+'/');
  for(const m of sitemap.matchAll(/<loc>https:\/\/netmirror\.ltd\/((?:category|explore)\/[\w-]+)<\/loc>/g))await visit(m[1].replace('/','-'),net+'/'+m[1]);
 }
 console.log(site,{done,miss,unique:seen.size});
}
if(require.main===module){
 if(!root)throw Error('Provide a catalog cache folder');
 Promise.all(['n','p'].map(k=>collect(k).catch(e=>{console.error(k,e.message);process.exitCode=1;})));
}
