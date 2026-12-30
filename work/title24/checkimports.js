const b=require('fs').readFileSync(process.argv[2]),u=i=>b.readUInt32BE(i);
let n=0;
for(let i=24;i<24+8*u(20);i+=8)if(u(i)===0x103ff){
 let o=u(i+4),p=o+12+u(o+4);
 for(let j=0;j<u(o+8);j++){
 if(u(p+28)!==0x20449700||u(p+32)!==0x20074500)throw Error("Xbox import version mismatch");
 n++;p+=u(p);
 }}
if(n!==2)throw Error("Missing imports");
console.log("Xbox imports verified: 17559 / 1861");
