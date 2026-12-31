// Read listing metadata only. Reuse successful checks, store no playback URLs.
const fs=require('node:fs'),path=require('node:path'),{setTimeout:wait}=require('node:timers/promises');
const here=s=>path.join(__dirname,s),state=process.argv[2];
if(!state)throw Error('Pass a local results file. Use --export to publish the updated header.');
const base=fs.readFileSync(here('available36.h'),'utf8');
const results=new Map([...base.matchAll(/^\{([1-9]\d*),(\d+)\}/gm)].map(m=>[+m[1],+m[2]]));
const lists=[[],[]],known=new Set();
for(const m of fs.readFileSync(here('snapshot33.h'),'utf8').matchAll(/^"([12])\\t(\d+)\\t/gm)){
 const list=lists[m[1]-1];list.push(+m[2]);known.add(+m[2]);
}
function record(id,season){
 if(!known.has(id)||!Number.isInteger(season)||season< -1||season>99999)return;
 if(!results.has(id)||season>=0)results.set(id,season);
}
if(fs.existsSync(state))for(const row of fs.readFileSync(state,'utf8').split(/\r?\n/)){
 if(/^\d+,-?\d+$/.test(row))record(...row.split(',').map(Number));
}
function summary(){
 const positives=[...results].filter(([,season])=>season>=0);
 console.log({checked:results.size,upbolt:positives.length,films:positives.filter(([,s])=>!s).length});
 if(process.argv.includes('--export')){
  const lines=positives.map(([id,season])=>'{'+id+','+season+'},').join('\n');
  fs.writeFileSync(here('available37.h'),base.slice(0,base.indexOf('\n{')+1).replace('ready36','ready37')+lines+'\n{0,0}};\n');
 }
}
async function main(){
 summary();if(process.argv.includes('--export'))return;
 const queue=[];
 for(let k=150;k<lists[0].length;k++){
  if(k%3==0&&lists[1][k/3+100])queue.push([lists[1][k/3+100],1]);
  queue.push([lists[0][k],0]);
 }
 // Sample older listings across the full index, without increasing request rate.
 if(process.argv.includes('--sample')){
  queue.length=0;
  for(let i=0;i<500;i++){
   const kind=i%3===2?1:0,list=lists[kind],offset=kind?600:1450;
   queue.push([list[offset+Math.floor(i*(list.length-offset)/500)],kind]);
  }
 }
 let errors=0,done=0,requested=0;
 const limit=Math.max(1,Math.min(2000,+process.argv[3]||500));
 for(const [id,series] of queue){
  if(results.has(id))continue;
  if(fs.existsSync(state+'.stop')||requested>=limit)break;
  requested++;
  await wait(350);
  const query=series?'getEpisodes&season=1&idItem='+id:'viewItem&id='+id;
  try{
   const r=await fetch('https://megafrixapi.com/desktop/1.2.2/?page='+query,{signal:AbortSignal.timeout(8500),redirect:'error',headers:{'User-Agent':'Cine360/0.37'},...(series?{method:'POST',body:new URLSearchParams({userEpisodes:'[]'})}:{})});
   if(r.status===429||r.status===403){console.log('Stop HTTP',r.status);break;}
   if(!r.ok)throw Error('HTTP '+r.status);
   const s=await r.text();
   if(!/data-more=|card-episode|(?:br|eng)\s*:/i.test(s))continue;
   const found=[...s.matchAll(/\b(?:br|eng)["']?\s*:\s*["']([^"']*)/g)].some(m=>m[1].split(',').some(x=>/^https:\/\/(?:[a-z0-9-]+\.)*upbolt\.to\/[^\s?#][^\s#]*$/.test(x.trim())));
   const season=found?series:-1;
   fs.appendFileSync(state,id+','+season+'\n');record(id,season);
   if(++done%50===0)summary();
  }catch(e){if(++errors>=6)break;}
 }
 summary();
}
main().catch(e=>{console.error(e.message);process.exitCode=1;});
