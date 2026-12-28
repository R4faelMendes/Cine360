const fs=require('fs'),list=require('./catalog.json');
let src='static const int total[]={'+list.map(l=>l.length)+'};\n';
let rows=[],files=[],count=0;
list.forEach((l,t)=>l.forEach(({id,n,y,eps})=>{
 let seasons=eps.map(([s,...v])=>{
 const a=[...new Set(v)]; count+=a.length;
 a.forEach(e=>files.push(id+'-'+s+'-'+e+'.mpg   '+n+' T'+s+' E'+e));
 return '{'+[s,a.length,'{'+a+'}']+'}';
 });
 if(!t)files.push(id+'.mpg   '+n);
 rows.push('{'+[JSON.stringify(id),JSON.stringify(n),JSON.stringify(y),seasons.length,'{'+(seasons.join(',')||'{0}')+'}']+'}');
}));
console.log(count);
src+='typedef struct {int num,len,ep[128];} Season;\nstatic const struct {const char *id,*name,*year;int seasons; Season list[8];} items[]={\n'+rows.join(',\n')+'};\n';
fs.writeFileSync('source/list.h',src);fs.writeFileSync('Arquivos.txt',files.join('\r\n'));
