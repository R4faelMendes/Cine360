static int upbolt17(char *page,char *out){
 char *p=page;*out=0;
 while((p=find5(p,"sources:"))){
 while(*p&&*p<=32)p++;
 if(!prefix6(p,"[{file:"))continue;
 char *q=p+7;while(*q&&*q<=32)q++;
 if(*q!=34&&*q!=39)continue;
 char quote=*q++;char *end=q;
 while(*end&&*end!=quote&&end-q<500)end++;
 if(*end!=quote||end-q>=500||!prefix6(q,"https://"))continue;
 char tmp[501];memcpy(tmp,q,end-q);tmp[end-q]=0;
 char *slash=strchr(tmp+8,'/');
 if(!slash||slash-(tmp+8)<11||memcmp(slash-10,".upbolt.to",10))continue;
 if(!supported6(tmp)||target6(tmp,0))continue;
 add(out,tmp);return 1;
 }
 return 0;
}
