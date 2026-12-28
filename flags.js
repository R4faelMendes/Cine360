const fs=require('fs'),b=fs.readFileSync('work/usr/local/xenon/usr/lib/libxenon.a');
for(let p=8;p<b.length;){
 const len=parseInt(b.toString('ascii',p+48,p+58)),o=p+60;p=o+len+(len%2);
 if(b.readUInt32BE(o)!=0x7f454c46)continue;
 const sh=i=>o+b.readUInt32BE(o+32)+i*40,tab=o+b.readUInt32BE(sh(b.readUInt16BE(o+50))+16);
 for(let j=0;j<b.readUInt16BE(o+48);j++){
 const a=sh(j),s=tab+b.readUInt32BE(a),name=b.toString('ascii',s,b.indexOf(0,s));
 if(['.except','.pagetable','.elfldr'].includes(name)){
 console.log(name,b.readUInt32BE(a+8));b.writeUInt32BE(name=='.pagetable'?3:6,a+8)}
 }
}
fs.writeFileSync('work/libfixed.a',b)
