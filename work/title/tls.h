#include <stdint.h>
#include <string.h>
#include "bearssl.h"
#include "root.h"
#define SERVER "megafrixapi.com"
static br_ssl_client_context client;
static br_x509_minimal_context chain;
static br_x509_decoder_context cert;
static br_x509_trust_anchor anchor;
static unsigned char dn[512],iobuf[BR_SSL_BUFSIZE_BIDI];
static char response[196608];
static void append_dn(void *ctx,const void *data,size_t n){
 if(anchor.dn.len+n<=sizeof dn){memcpy(dn+anchor.dn.len,data,n);anchor.dn.len+=n;}
}
static int download(int socket,unsigned days,unsigned seconds,unsigned char seed[48]){
 anchor.dn.data=dn;anchor.dn.len=0;anchor.flags=BR_X509_TA_CA;
 br_x509_decoder_init(&cert,append_dn,0);
 br_x509_decoder_push(&cert,root_cert,sizeof root_cert);
 const br_x509_pkey *pk=br_x509_decoder_get_pkey(&cert);if(!pk)return 2;anchor.pkey=*pk;
 br_ssl_client_init_full(&client,&chain,&anchor,1);
 br_x509_minimal_set_time(&chain,days,seconds);
 br_ssl_engine_set_buffer(&client.eng,iobuf,sizeof iobuf,1);
 br_ssl_engine_inject_entropy(&client.eng,seed,48);
 if(!br_ssl_client_reset(&client,SERVER,0))return 3;
 br_sslio_context io;br_sslio_init(&io,&client.eng,reader,&socket,writer,&socket);
 const char req[]="GET /desktop/1.2.2/?page=home HTTP/1.0\r\nHost: " SERVER "\r\nUser-Agent: Cine360/0.4\r\nAccept-Encoding: identity\r\nConnection: close\r\n\r\n";
 if(br_sslio_write_all(&io,req,sizeof req-1)<0||br_sslio_flush(&io)<0)return 100+br_ssl_engine_last_error(&client.eng);
 unsigned n=0;
 while(n<sizeof response-1){
 int r=br_sslio_read(&io,response+n,sizeof response-1-n);if(r<=0)break;n+=r;
 }
 response[n]=0;
 if(n<12||memcmp(response+9,"200",3))return 4;
 return 0;
}
static char live[60][88];static unsigned count;
static int parse_titles(void){
 count=0;const char tag[]="<h3 class=\"title\">";
 for(char *p=response;*p&&count<60;p++){
 if(*p!='<'||strlen(p)<sizeof tag||memcmp(p,tag,sizeof tag-1))continue;
 p+=sizeof tag-1;unsigned n=0;
 while(*p&&*p!='<'&&n<87)live[count][n++]=*p++;
 if(!*p)break;
 live[count++][n]=0;
 }
 return count?0:5;
}
