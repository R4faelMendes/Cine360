const fs=require('node:fs');
const {createCanvas,Path2D}=require('@napi-rs/canvas');
const lime='#BEFC69',ice='#F6FBF5',dark='#07160F';
const data=[
  [0,0,lime,'M 110.49 27.06 A 60 60 0 1 0 110.49 100.94 L 92.37 87.16 A 37.5 37.5 0 1 1 92.37 40.84 Z M 54 42.5 Q 54 37.2 59 40 L 98.3 60.9 Q 104 64 98.3 67.1 L 59 88 Q 54 90.8 54 85.5 Z'],
  [135,28,ice,'M 67 24 H 49 C 47 18 42 15 35 15 C 23 15 18 23 18 36 C 18 49 24 57 35 57 C 43 57 47 54 50 47 H 68 C 65 64 53 73 35 73 C 13 73 0 59 0 36 C 0 13 14 -1 35 -1 C 52 -1 64 8 67 24 Z'],
  [211,28,ice,'M0 0 H18 V72 H0 Z'],
  [240,28,ice,'M0 72 V0 H17 L48 42 V0 H65 V72 H48 L17 30 V72 Z'],
  [316,28,ice,'M0 0 H56 V15 H18 V28 H52 V43 H18 V57 H56 V72 H0 Z'],
  [381,28,lime,'M1 22 C2 5 15 -1 31 -1 C48 -1 59 7 59 19 Q59 30 48 34 Q62 38 62 51 C62 65 49 73 31 73 C13 73 1 65 0 49 H18 Q19 59 31 59 C39 59 44 56 44 50 C44 45 40 42 31 42 H23 V29 H31 C38 29 41.5 26 41.5 21 C41.5 16 38 13 31 13 Q20 13 19 22 Z'],
  [450,28,lime,'M61 19 H43 Q41 13 33 13 C22 13 18 22 18 32 C22 27 28 24 37 24 C53 24 63 33 63 48 C63 64 51 73 33 73 C12 73 0 60 0 37 C0 11 14 -1 33 -1 C49 -1 59 7 61 19 Z M20 48 C20 55 25 59 33 59 C41 59 45 55 45 48 C45 41 40 37.5 33 37.5 C25 37.5 20 42 20 48 Z'],
  [520,28,lime,'M0 36 C0 12 12 -1 33 -1 C54 -1 66 12 66 36 C66 60 54 73 33 73 C12 73 0 60 0 36 Z M18 36 C18 52 23 58 33 58 C43 58 48 52 48 36 C48 20 43 14 33 14 C23 14 18 20 18 36 Z']
];
const which=k=>k==='mark'?data.slice(0,1):k==='type'?data.slice(1):data;
function logo(ctx,k,x,y,w){
 const bounds=k==='mark'?[0,0,128,128]:k==='type'?[135,27,451,74]:[0,0,590,128];
 const s=w/bounds[2];ctx.save();ctx.translate(x-s*bounds[0],y-s*bounds[1]);ctx.scale(s,s);
 for(const [a,b,ink,d] of which(k)){ctx.save();ctx.translate(a,b);ctx.fillStyle=ink;ctx.fill(new Path2D(d),'evenodd');ctx.restore()}
 ctx.restore();
}
function svg(k,w,h){return '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 '+w+' '+h+'" width="'+w+'" height="'+h+'" fill-rule="evenodd"><title>Cine360</title>\n'+which(k).map(([x,y,ink,d])=>'  <path transform="translate('+x+' '+y+')" fill="'+ink+'" d="'+d+'"/>').join('\n')+'\n</svg>\n'}
function rgba(c){return Buffer.from(c.getContext('2d').getImageData(0,0,c.width,c.height).data)}
function png(c,p){fs.writeFileSync(p+'.png',c.toBuffer('image/png'))}
function asset(c,p){png(c,'build/PNG/'+p);fs.writeFileSync('build/'+p+'.rgba',rgba(c))}
fs.mkdirSync('build/PNG',{recursive:true});
for(const [k,name,w,h] of [['logo','Logo-Cine360',590,128],['mark','Simbolo-Cine360',128,128]]){
 const base='build/PNG/'+name;
 fs.writeFileSync(base+'.svg',svg(k,w,h));
 const mult=k==='mark'?8:3;
 const c=createCanvas(w*mult,h*mult);logo(c.getContext('2d'),k,0,0,c.width);png(c,base);
}
{
 const c=createCanvas(64,64),x=c.getContext('2d');
 x.beginPath();x.roundRect(0,0,64,64,13);x.fillStyle=dark;x.fill();
 logo(x,'mark',6,5,54);asset(c,'Icone');
}
{
 const c=createCanvas(420,95);logo(c.getContext('2d'),'logo',4,3,412);asset(c,'Banner');
}
// Single byte per pixel. Channel order in the Cine360 framebuffer is 0xBBGGRR.
// Colour is determined by column. Only an antialias mask is stored.
{
 const w=236,h=52,c=createCanvas(w,h);logo(c.getContext('2d'),'logo',0,.4,w);
 const pix=rgba(c),rows=[];
 for(let i=0;i<h;i++){
  const mask=[];
  for(let j=0;j<w;j++){
   const pos=(i*w+j)*4,a=pix[pos+3];
   if(a>100&&((pix[pos+2]<180)!==(j<49||j>=151)))throw Error('ink bounds');
   mask.push(a);
  }
  rows.push(' {'+mask.join(',')+'}');
 }
 fs.writeFileSync('build/brand42.h','// Cine360 wordmark, 1080p. Generated with logo.cjs from the master paths.\nstatic const unsigned char brand42[52][236]={\n'+rows.join(',\n')+'\n};\n');
}
module.exports={logo,lime,ice,dark,png,asset,rgba};
