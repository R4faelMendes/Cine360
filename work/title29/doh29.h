// Parse only IPv4 answers inside the DNS JSON response. Pack in network order
// for PowerPC. Never use resolver output as a host name or request path.
static unsigned ipv4_29(const char *p){
 unsigned ip=0;
 for(unsigned i=0;i<4;i++){
  unsigned octet=0,n=0;
  while(*p>='0'&&*p<='9'){if(++n>3)return 0;octet=octet*10+*p++-'0';}
  if(!n||octet>255||*p++!=(i==3?'"':'.'))return 0;
  ip=(ip<<8)|octet;
 }
 unsigned a=ip>>24,b=(ip>>16)&255;
 if(!a||a==10||a==127||a>=224||(a==169&&b==254)||(a==172&&b>=16&&b<32)||
    (a==192&&b==168)||(a==100&&b>=64&&b<128))return 0;
 return ip;
}
static unsigned answers29(char *json,unsigned *second){
 *second=0;
 if(!json||!strstr(json,"\"Status\":0,")||!strstr(json,"\"TC\":false"))return 0;
 char *p=strstr(json,"\"Answer\":[");
 if(!p)return 0;
 char *end=strchr(p,']');if(!end)return 0;
 unsigned first=0;
 while((p=strstr(p,"\"type\":1,"))&&p<end){
  p+=9;char *stop=strchr(p,'}');if(!stop||stop>end)break;
  char *data=strstr(p,"\"data\":\"");
  if(data&&data<stop){
   unsigned ip=ipv4_29(data+8);
   if(!first)first=ip;
   else if(ip&&first!=ip){*second=ip;break;}
  }
  p=stop+1;
 }
 return first;
}
