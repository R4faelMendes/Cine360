const fs=require('fs'),assert=require('assert'),b=fs.readFileSync('work/linked.elf');
const u=i=>b.readUInt32BE(i),h=i=>b.readUInt16BE(i),put=(i,x)=>b.writeUInt32BE(x>>>0,i),fix=i=>{assert(u(i)>=0x80000000);put(i,u(i)-0x80000000)};
assert(u(0)==0x7f454c46&&b[4]==1&&b[5]==2&&h(18)==20&&h(16)==2);
fix(24);let valid=false;
for(let j=0;j<h(44);j++){
 let i=u(28)+j*h(42);if(u(i)!=1)continue;
 fix(i+8);fix(i+12);
 let off=u(i+4),addr=u(i+8),size=u(i+16);
 console.log({off,addr,size,mem:u(i+20),flags:u(i+24)});
 assert(addr+u(i+20)<0x1e000000&&off+size<=b.length);
 if(u(24)>=addr&&u(24)<addr+size){
 let entry=off+u(24)-addr;assert(u(entry+4)==0x5f617267);valid=true;}
}
assert(valid);
for(let j=0;j<h(48);j++){
 let i=u(32)+j*h(46);if(u(i+8)&2)fix(i+12);
 if(u(i+4)==2)for(let pos=u(i+16);pos<u(i+16)+u(i+20);pos+=16)
 if(h(pos+14)>0&&h(pos+14)<0xff00&&u(pos+4)>=0x80000000)fix(pos+4)
}
console.log('entry',u(24));
fs.writeFileSync('work/usb4/xenon.elf',b);



