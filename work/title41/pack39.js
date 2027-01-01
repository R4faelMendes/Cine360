// Build an offline metadata table from checked public TV Câmara listings.
// The broadcaster serves the unmodified MP4 to the viewer on demand.
const fs=require('node:fs'),path=require('node:path');
const dir=process.argv[2],seen=new Set();
const rows=fs.readdirSync(dir).filter(f=>/^\d+\.json$/.test(f)).map(f=>JSON.parse(fs.readFileSync(path.join(dir,f)))).sort((a,b)=>+b.id-Number(a.id));
let text='// TV Câmara (Câmara dos Deputados, CC BY-NC-ND) and TV Assembleia MG. See README.md.\n'+
 'typedef struct {unsigned id;const char *title,*date,*media,*poster;} Public39;\nstatic const Public39 public39[]={\n';
const quote=x=>JSON.stringify(x).replace(/\?/g,'\\?');
for(const {id,title,year,media,art,size,page} of rows){
 if(!/^\d{5,8}$/.test(id)||!/^(?:\d{4})?$/.test(year)||!title||Buffer.byteLength(title)>126||
    !page.startsWith('https://www.camara.leg.br/tv/documentarios/'+id+'-')||
    !/^https:\/\/imagem\.camara\.leg\.br\/internet\/midias\/(?:Tv|TV)\/[^\s\\"?#]+\.mp4$/.test(media)||
    media.includes('..')||media.length>=460||size<4096||size>=2147483648||
    !/^https:\/\/www\.camara\.leg\.br\/imagens-radio\/[\w/-]+\.jpg$/.test(art)||art.length>=460||art.includes('..'))throw Error('Invalid record '+id);
 if(seen.has(media))continue;
 seen.add(media);text+='{'+[id,quote(title.replace(/^Minidocumentário\s*\|\s*/i,'')),quote(year),quote(media),quote(art)].join(',')+'},\n';
}
// Store the final same-origin MP4 after the broadcaster's player redirect.
// IDs stay distinct from the other broadcaster even after a catalog refresh.
for(const [id,title,date,photo,video] of [
 [1299385,'Memórias Rompidas','2018','740/201/1740201','299/385/1299385.mp4'],
 [2472016,'5 NOV 15: marcas da tragédia','2025','472/18/2472018','472/16/2472016.mp4']
]){
 const root='https://mediaserver.almg.gov.br/acervo/';
 text+='{'+[100000000+id,quote(title),quote(date),quote(root+video),quote(root+photo+'.jpg')].join(',')+'},\n';
}
if(!seen.size||seen.size>600)throw Error('Unexpected size');
fs.writeFileSync(path.join(__dirname,'public39.h'),text+'};\n');console.log('TV Câmara',seen.size);
