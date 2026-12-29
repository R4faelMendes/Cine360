static U positions6[2049],time6[2049],nclock6;
static U timeline6(U index,U delay){
 if(!nclock6||!index||index>=nclock6)return delay;
 U ticks=time6[index]-time6[index-1];
 return ticks>=900&&ticks<=18000?ticks*100/9:delay;
}
static __attribute__((unused)) U reference_frames6(U bytes,U total){
 if(total<2||total>=2048||positions6[0]!=0)return bytes;
 positions6[total]=bytes;
 U dst=0,retained=0;
 for(U i=0;i<total;i++){
 U from=positions6[i],end=positions6[i+1];int disposable=0;
 for(U j=from;j+4<=end;j++)if(!block6[j]&&!block6[j+1]&&block6[j+2]==1){
 U h=block6[j+3];if((h&31)==1||(h&31)==5){disposable=(h==1);break;}}
 if(disposable)continue;
 memmove(block6+dst,block6+from,end-from);dst+=end-from;
 time6[retained++]=time6[i];
 }
 nclock6=retained;return dst;
}


