// Only attempt providers that advertise Portuguese. Stop after the first
// video frame, a cancel request or successful completion.
static int automatic38(void){
 int last=16;
 unsigned id=pob38(ee);
 original35=lastHttp29=0;
 for(int pass=0;pass<3;pass++){
  if(keys()&0x2000)return 0;
  int r;
  if(pass==0){
   if(!hasBR35(ee))continue;
   r=provider6(ee);
  }else{
   if(pass==1?!id:!mirror38(ee))continue;
   char url[512];url[0]=0;
   status5("Conferindo áudio em português...  B cancela.");
   r=pass==1?mix38(id,url):net38(active38->net,sn?seasons[ss]:0,sn?epnum[ee]:0,url);
   if(keys()&0x2000||(!r&&!*url))return 0;
   if(!r)r=play_url6(url);
   if(r==18)lastHttp29=http12;
  }
  trace29("Auto route",pass);trace29("Route result",r);
  if(!r||firstFrame31)return r;
  if(r!=16&&(last==16||r!=38))last=r;
 }
 return last;
}
