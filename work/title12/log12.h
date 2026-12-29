static void event12(const char *step,int result){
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
