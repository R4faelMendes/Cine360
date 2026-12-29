const fs=require('fs'),crypto=require('crypto');
const c=require('tls').rootCertificates.map(x=>new crypto.X509Certificate(x)).find(x=>x.subject.includes('CN=Starfield Root Certificate Authority - G2'));
if(!c||!c.ca||!c.verify(c.publicKey))throw Error('root');
console.log(c.subject,c.fingerprint256);
let f='work/title16/roots.h',s=fs.readFileSync(f,'utf8');
if(!s.includes('cert13[]'))fs.writeFileSync(f,s.replace('#define ROOTS 13','static const unsigned char cert13[]={'+Array.from(c.raw).join(',')+'};\n#define ROOTS 14').replace('ca[ROOTS]={','ca[ROOTS]={{cert13,sizeof cert13},'));
