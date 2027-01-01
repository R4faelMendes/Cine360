// Xenia scans through unrelated sections on long forward jumps from the entry.
// Expand the two CR field copies in the title before assembly, without thunks.
const fs = require('fs');
const asm=fs.readFileSync(process.argv[2]||'main29.s','utf8').replace(/^\s*mcrf\s+([0-7]),\s*([0-7])\s*$/gm,(_,d,s)=>
 Array.from({length:4},(_,k)=>'\tcror '+(4*d+k)+', '+(4*s+k)+', '+(4*s+k)).join('\n'));
if(/\bmcrf\b/.test(asm)) throw Error('Unexpected CR field copy');
fs.writeFileSync(process.argv[3]||'inline29.s',asm);
