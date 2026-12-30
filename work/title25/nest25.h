static int nest25(const char *url){
 if(!prefix6(url,"https://"))return 0;
 const char *h=url+8,*end=strchr(h,'/');
 if(!end||strncmp(end,"/v/",3))return 0;
 return (end-h==12&&!memcmp(h,"vidnest.live",12))||(end-h>13&&!memcmp(end-13,".vidnest.live",13))||
 (end-h==10&&!memcmp(h,"vidnest.io",10))||(end-h>11&&!memcmp(end-11,".vidnest.io",11));
}
static int parse25(char *html,const char *base,char *out){
 char *v=find5(html,"sources: [{file:\"");
 if(!v)return 0;
 char *z=strchr(v,34);if(!z||z-v>460||z==v)return 0;
 char dest[470];memcpy(dest,v,z-v);dest[z-v]=0;
 return absolute6(out,dest,base)&&strlen(out)<500&&nest25(out)&&!target6(out,0);
}
static int type25(char *headers){
 char *end=find5(headers,"\r\n\r\n");if(!end)return 0;
 for(char *p=headers;p<end;p++)if(*p>='A'&&*p<='Z')*p+=32;
 char *p=find5(headers,"\r\ncontent-type:");if(!p||p>=end)return 0;
 while(*p==' '||*p==9)p++;
 if(prefix6(p,"video/mp4"))return 1;
 return (prefix6(p,"application/vnd.apple.mpegurl")||prefix6(p,"application/x-mpegurl")||prefix6(p,"audio/mpegurl"))?2:0;
}
