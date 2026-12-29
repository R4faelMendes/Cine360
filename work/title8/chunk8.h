static int unchunk8(unsigned n){
 unsigned pos=0,dst=0;
 while(pos<n){
 unsigned size=0,d=0;
 while(pos<n){
 unsigned c=block6[pos++];
 if(c=='\r'||c==';'){
 if(c==';'){while(pos<n&&block6[pos]!='\r')pos++;if(pos>=n)return 14;pos++;}
 if(!d||pos>=n||block6[pos++]!='\n')return 14;
 break;
 }
 if(c>='0'&&c<='9')c-='0';
 else if((c|32)>='a'&&(c|32)<='f')c=(c|32)-'a'+10;
 else return 14;
 if(++d>8)return 14;size=(size<<4)|c;
 }
 if(n-pos<2||size>n-pos-2)return 14;
 if(!size){if(!dst||block6[pos]!='\r'||block6[pos+1]!='\n')return 14;len6=dst;memset(block6+dst,0,64);return 0;}
 memmove(block6+dst,block6+pos,size);pos+=size;dst+=size;
 if(block6[pos++]!='\r'||block6[pos++]!='\n')return 14;
 }
 return 14;
}
