// Replace mcrf in our linked code with 4 equivalent cror operations for Xenia.
const fs=require("fs"),p="cine.elf",b=fs.readFileSync(p),map=fs.readFileSync("ff9.map","utf8");
const sym=n=>parseInt(map.split("\n").find(x=>x.split(" =")[0].trim().endsWith(" "+n)).slice(2,8),16);
let at=sym("cine_stubs"),limit=sym("cine_stubs_end"),end=at,start=sym("_start");
if(start!==65536||b.readUInt32BE(start)!==0x7c0802a6)throw Error("entry");
function jump(a,t){if(Math.abs(t-a)>=0x2000000)throw Error();b.writeUInt32BE(0x48000000|((t-a)&0x3fffffc),a)}
for(let i=start;i<end;i+=4){
 let op=b.readUInt32BE(i);if((op&~0x039c0000)!==0x4c000000)continue;
 if(at+20>limit)throw Error("space");
 jump(i,at);
 for(let k=0;k<4;k++){
 let d=((op>>>21)&28)+k,s=((op>>>16)&28)+k;
 b.writeUInt32BE(0x4c000382|(d<<21)|(s<<16)|(s<<11),at);at+=4;
 }
 jump(at,i+4);at+=4;
}
console.log("mcrf:",(at-end)/20);fs.writeFileSync(p,b);

