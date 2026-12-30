#include <stdio.h>
#include <string.h>
typedef unsigned U;
#include "cache25.h"
int main(void){
 int misses=0;for(U i=0;i<100;i++){
 unsigned long long t=1000000ULL*i;
 if(!cached25("example.org",t)){misses++;remember25("example.org",1,t);}
 }
 if(misses!=4||cached25("other.example.org",99500000)||cached25("example.org",0))return 1;
 cachedIp25=0;if(cached25("example.org",99500000))return 2;
 printf("DNS test: %d lookups, %d hits\n",misses,100-misses);return 0;
}
