static void event12(const char *step,int result){
 // Keep the first successful download/decode and every failure.
 static unsigned gets,decoded;
 if(!strcmp(step,"URL HLS"))gets=decoded=0;
 if(!result&&!strcmp(step,"HTTP GET")&&++gets>3&&gets%30)return;
 if(!result&&!strcmp(step,"TS decode")&&++decoded>1&&decoded%30)return;
 char line[260],*p=add(line,step);
 p=add(p," host=");copy5(p,host6,156,0);p+=strlen(p);
 p=num(add(p," HTTP="),http12);p=add(p," result=");
 if(result<0){p=add(p,"-");result=-result;}
 add(num(p,result),"\r\n");
#ifdef TEST_TRANSPORT
 printf("%s",line);
#else
 log6(line);
#endif
}
