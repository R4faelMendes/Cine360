// Build the TV Câmara documentary/series supplement from byte-range checks.
const fs=require('node:fs'),path=require('node:path'),dir=process.argv[2];
const groups=new Map([[148,"Brasilidade"],[921213,"Afirmativas!"],[1023110,"Caleidoscópio"],[900427,"Qual a Questão?"],[1067551,"Bora Entender"]]);
const quote=s=>JSON.stringify(s).replace(/\?/g,'\\?');
const current=fs.readFileSync(path.join(__dirname,"public39.h"),"utf8");
const latin=s=>s.toLowerCase().normalize("NFD").replace(/[\u0300-\u036f]/g,"");
const rows=fs.readdirSync(dir).filter(k=>/^\d+\.json$/.test(k)).map(k=>JSON.parse(fs.readFileSync(path.join(dir,k)))).sort((a,b)=>a.group-b.group||Number(a.id)-Number(b.id));
const urls=new Set(),films=[],shows=new Map(),titles=new Set();
for(const row of rows){
 const {id,year,media,art,page,size,group}=row;
 if(!/^\d{5,8}$/.test(id)||!/^(\d{4})?$/.test(year)||!row.title||!Number.isSafeInteger(group)||
    !/^https:\/\/www\.camara\.leg\.br\/tv\/[\w-]+\/\d+-[\w-]+\/?$/.test(page)||!page.includes('/'+id+'-')||
    !/^https:\/\/imagem\.camara\.leg\.br\/internet\/midias\/tv\/[^?#]+\.mp4$/i.test(media)||media.length>=460||media.includes("..")||
    !/^https:\/\/www\.camara\.leg\.br\/imagens-radio\/[\w\/-]+\.jpg$/.test(art)||art.length>=460||!(size>4096&&size<2147483648))continue;
 if(current.includes("{"+id+",")||current.includes(quote(media))||urls.has(media))continue;
 urls.add(media);
 if(groups.has(group)){
  if(/audiodescri|libras/.test(latin(row.title)))continue;
  row.title=row.title.replace(/^(Brasilidade|Afirmativas!?|Caleidoscópio|Qual a Questão\??|Bora Entender)\s*[-:–|]\s*/i,"");
  const key=group+"-"+latin(row.title).replace(/[^a-z0-9]/g,'');
  if(titles.has(key))continue;
  titles.add(key);
  if(!shows.has(group))shows.set(group,[]);
  shows.get(group).push(row);
 }else if(Buffer.byteLength(row.title)<127)films.push(row);
}
const header=(r,id=r.id,name=r.title)=>"{"+[id,quote(name),quote(r.year),quote(r.media),quote(r.art)].join(",")+"}";
const meta=films.map(r=>header(r)),episodes=[];
for(const [group,list] of shows){
 if(list.length>128)throw Error('season capacity');
 const key=200000000+group;
 meta.push(header(list[list.length-1],key,groups.get(group)));
 for(const r of list)episodes.push('{'+key+','+header(r)+'}');
}
if(!episodes.length||!meta.length)throw Error("empty TV index");
const text="// Checked public MP4 listings from TV Câmara. See README.md for attribution.\n"+
 "static const Public39 tv40[]={\n"+meta.join(",\n")+"\n};\n"+
 "static const struct {unsigned group;Public39 info;} parts40[]={\n"+episodes.join(",\n")+"\n};\n";
fs.writeFileSync(path.join(__dirname,"public40.h"),text);
console.log({films:films.length,series:shows.size,episodes:episodes.length});
