#include <stdint.h>
#include <string.h>
#include "bearssl.h"
#include "roots.h"
#define SERVER "megafrixapi.com"
static char host6[160]=SERVER;
static br_ssl_client_context client;
static br_x509_minimal_context chain;
static br_x509_decoder_context cert;
static br_x509_trust_anchor trusted[ROOTS],anchor;
static unsigned char storage6[ROOTS][1600];
static unsigned trust_count;
static unsigned char dn[512],iobuf[BR_SSL_BUFSIZE_BIDI];
static char response[196608];
#include "net.h"
static void append_dn(void *ctx,const void *data,size_t n){(void)ctx;
 if(anchor.dn.len+n<=sizeof dn){memcpy(dn+anchor.dn.len,data,n);anchor.dn.len+=n;}
}
static int download(int socket,unsigned days,unsigned seconds,unsigned char seed[48]){
 if(!trust_count)for(unsigned i=0;i<ROOTS;i++){anchor.dn.data=dn;anchor.dn.len=0;anchor.flags=BR_X509_TA_CA;
 br_x509_decoder_init(&cert,append_dn,0);
 br_x509_decoder_push(&cert,ca[i].der,ca[i].size);
 const br_x509_pkey *pk=br_x509_decoder_get_pkey(&cert);if(!pk)continue;anchor.pkey=*pk;
 unsigned char *d=storage6[i];memcpy(d,dn,anchor.dn.len);anchor.dn.data=d;d+=anchor.dn.len;
 if(pk->key_type==BR_KEYTYPE_RSA){
 br_rsa_public_key *k=&anchor.pkey.key.rsa;
 if(k->nlen+k->elen>1000)continue;
 memcpy(d,k->n,k->nlen);k->n=d;d+=k->nlen;memcpy(d,k->e,k->elen);k->e=d;
 }else if(pk->key_type==BR_KEYTYPE_EC){
 br_ec_public_key *k=&anchor.pkey.key.ec;
 if(k->qlen>1000)continue;memcpy(d,k->q,k->qlen);k->q=d;
 }else continue;
 trusted[trust_count++]=anchor;
 }
 if(!trust_count)return 2;
 br_ssl_client_init_full(&client,&chain,trusted,trust_count);
 br_x509_minimal_set_time(&chain,days,seconds);
 br_ssl_engine_set_buffer(&client.eng,iobuf,sizeof iobuf,1);
 br_ssl_engine_inject_entropy(&client.eng,seed,48);
 if(!br_ssl_client_reset(&client,host6,0))return 3;
 br_sslio_context io;br_sslio_init(&io,&client.eng,reader,&socket,writer,&socket);
 char req[1200];make_req(req);
 if(br_sslio_write_all(&io,req,strlen(req))<0||br_sslio_flush(&io)<0)return 100+br_ssl_engine_last_error(&client.eng);
 return read_reply(&io);
}
#include "parse.h"
