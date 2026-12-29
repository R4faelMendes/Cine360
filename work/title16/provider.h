static char providers[128][3][256];
static int supported6(char *s){return find5(s,".mp4")||find5(s,".m3u8");}
static void providers6(char *p,char *end,unsigned index){
 memset(providers[index],0,sizeof providers[index]);char *br=find5(p,"br: '"),*other=find5(p,"br: \"");
 if(!br||(other&&other<br))br=other;
 if(!br||(end&&br>=end))return;
 for(int i=0;i<3&&*br;i++){
 char *start=br;
 while(*br&&*br!=','&&*br!='\''&&*br!='"'&&(!end||br<end))br++;
 if(br-start<256&&prefix6(start,"https://")){
 memcpy(providers[index][i],start,br-start);providers[index][i][br-start]=0;}
 if(*br!=',')break;br++;
 }
}
static void direct5(char *page,char *end,char *out){
 *out=0;
 char *p=find5(page,"<video");if(!p||(end&&p>=end))return;
 char *close=find5(p,"</video>");if(!close||(end&&close>end))return;
 while((p=find5(p,"src="))&&p<close){
 char quote=*p;if(quote!='\"'&&quote!='\'')continue;
 char tmp[512];copy5(tmp,++p,sizeof tmp,quote);
 if(!supported6(tmp))continue;
 char base[820];add(add(add(base,"https://"),host6),path);
 if(absolute6(out,tmp,base))return;
 }}

