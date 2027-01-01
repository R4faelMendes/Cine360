// Check only public listing metadata. No video or playback addresses are stored.
const fs=require('node:fs'),path=require('node:path');
const {setTimeout:wait}=require('node:timers/promises');
const root=process.argv[2];if(!root)throw Error('Supply listings folder');
let ok=[],total=0,miss=0,errors=0;
async function meta(query,post=false){
 await wait(350);
 const r=await fetch('https://megafrixapi.com/desktop/1.2.2/?page='+query,{signal:AbortSignal.timeout(8000),redirect:'error',headers:{'User-Agent':'Cine360/0.36'},...(post?{method:'POST',body:new URLSearchParams({userEpisodes:'[]'})}:{})});
 if(!r.ok)throw Error('HTTP '+r.status);return r.text();
}
function save(){
 const rows=ok.map(a=>'{'+a.join(',')+'},').join('\n');
 fs.writeFileSync(path.join(__dirname,'available36.h'),'// Confirmed Upbolt listing IDs and first matching season. No URLs.\nstatic const struct {unsigned id,season;} ready36[]={\n'+rows+'\n{0,0}};\n');
}
async function check(id,series){
 if(!/^[1-9]\d{0,9}$/.test(id))return;
 const found=s=>[...s.matchAll(/\b(?:br|eng):\s*["']([^"']+)/g)].some(m=>m[1].split(',').some(x=>/^https:\/\/upbolt\.to\/\S+/.test(x.trim())));
 let season=0,s;
 if(series){season=1;s=await meta('getEpisodes&season=1&idItem='+id,true);}
 else s=await meta('viewItem&id='+id);
 if(found(s)){ok.push([+id,season]);save();}else miss++;
}
(async()=>{
 save();
 const todo=new Map();
 for(const m of fs.readFileSync(path.join(__dirname,'seeds32.h'),'utf8').matchAll(/\{"(\d+)".*?,([01])\}/g))todo.set(m[1],Number(m[2]));
 for(const id of ['66630113','66630148'])todo.set(id,0);
 for(let page=1;page<=5;page++){
  const rows=[1,2].map(t=>JSON.parse(fs.readFileSync(path.join(root,t+'-'+page+'.json'),'utf8')));
  for(let i=0;i<30;i++)for(let j=0;j<2;j++){const entry=rows[j][i];if(entry)todo.set(entry[0],j);}
 }
 for(const [id,series] of todo){
  try{await check(id,series);}catch(e){if(++errors>=6||/HTTP 429/.test(e.message))break;}
  if(++total%30===0)console.log({total,ok:ok.length,miss,errors});
 }
 console.log({total,ok:ok.length,films:ok.filter(x=>!x[1]).length,miss,errors});
})();
