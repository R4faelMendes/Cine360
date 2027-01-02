const {logo,lime,ice,dark,png,asset}=require('./logo.cjs');
const {createCanvas,loadImage,GlobalFonts}=require('@napi-rs/canvas');
const assert=require('node:assert/strict');
if(!GlobalFonts.registerFromPath('font.ttf','Manrope'))throw Error('Manrope');
function label(ctx,s,x,y,sz,style,col,align='left',spacing=0){
 ctx.save();ctx.font=style+' '+sz+'px Manrope';ctx.fillStyle=col;ctx.textAlign=align;
 ctx.letterSpacing=spacing+'px';ctx.fillText(s,x,y);ctx.restore();
}
async function main(){
 const plates=await loadImage('eclipse.png');assert.equal(plates.width*2,plates.height*3);
 const hi=createCanvas(1800,1200),g=hi.getContext('2d');g.scale(2,2);
 g.imageSmoothingEnabled=true;g.imageSmoothingQuality='high';g.drawImage(plates,0,0,900,600);
 // Back
 logo(g,'logo',37,39,143);
 label(g,'Sua próxima',37,146,46,'800',ice,'left',-1.4);
 label(g,'sessão.',37,193,46,'800',lime,'left',-1.4);
 label(g,'Filmes e séries em português.',39,232,16,'600',ice);
 label(g,'Salve sua lista e continue de onde parou.',39,255,16,'600',ice);
 g.fillStyle=lime;g.fillRect(40,524,30,2);
 label(g,'XBOX 360',39,556,12,'800',ice,'left',2);
 label(g,'HOMEBREW',365,556,11,'800',lime,'right',2);
 // Spine
 g.fillStyle=dark;g.fillRect(425,0,50,600);
 g.fillStyle='#283F29';g.fillRect(425,0,1,600);g.fillRect(474,0,1,600);
 logo(g,'mark',434.5,22,33);
 g.save();g.translate(463,218);g.rotate(Math.PI/2);logo(g,'type',0,0,162);g.restore();
 g.save();g.translate(446,544);g.rotate(Math.PI/2);label(g,'XBOX 360',0,0,10,'800',ice,'center',1);g.restore();
 // Front
 logo(g,'mark',621,141,134);
 logo(g,'type',515,465,345);
 label(g,'FILMES  E  SÉRIES',689,556,13,'800',ice,'center',4.8);
 png(hi,'build/PNG/Capa-HD');
 const front=createCanvas(840,1200);front.getContext('2d').drawImage(hi,960,0,840,1200,0,0,840,1200);png(front,'build/PNG/Frente');
 const thumb=createCanvas(900,600),t=thumb.getContext('2d');t.imageSmoothingEnabled=true;t.imageSmoothingQuality='high';t.drawImage(hi,0,0,900,600);
 asset(thumb,'Capa');
}
main().catch(e=>{console.error(e);process.exit(1)});
