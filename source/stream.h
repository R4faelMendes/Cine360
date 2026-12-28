#include <string.h>
#include <network/network.h>
#include <lwip/tcp.h>
static struct tcp_pcb *conn;
static int ready,finished,failed,online,headers;
static char request[640],head[4096];
static unsigned headlen,used,first;
static uint64_t activity;
static unsigned char queue[262144];
static int parse_url(char *url,ip_addr_t *ip,unsigned *port){
 unsigned a,b,c,d;int n=0;
 url[strcspn(url,"\r\n")]=0;
 if(strlen(url)>400||sscanf(url,"http://%3u.%3u.%3u.%3u%n",&a,&b,&c,&d,&n)!=4||
 a==0||a>=224||a==127||b>255||c>255||d>255)return 0;
 char *path=url+n;*port=80;
 if(*path==':'){n=0;if(sscanf(path,":%5u%n",port,&n)!=1||!*port||*port>65535)return 0;path+=n;}
 if(*path!='/')return 0;
 for(char *s=path;*s;s++)if(*s<=32||*s>=127)return 0;
 IP4_ADDR(ip,a,b,c,d);
 snprintf(request,sizeof request,"GET %s HTTP/1.0\r\nHost: %u.%u.%u.%u:%u\r\nConnection: close\r\nAccept-Encoding: identity\r\n\r\n",path,a,b,c,d,*port);
 return 1;
}
static void consume(unsigned char *p,unsigned len){
 while(!headers&&len){
 if(headlen>=sizeof head-1){failed=6;return;}
 head[headlen++]=*p++;len--;head[headlen]=0;
 if(headlen>=4&&!memcmp(head+headlen-4,"\r\n\r\n",4)){
 if(strncmp(head,"HTTP/1.0 200 ",13)&&strncmp(head,"HTTP/1.1 200 ",13)){failed=6;return;}
 for(unsigned i=0;i<headlen;i++)if(head[i]>='A'&&head[i]<='Z')head[i]+=32;
 if(strstr(head,"transfer-encoding:")||strstr(head,"content-encoding:")||strstr(head,"text/html")){failed=6;return;}
 headers=1;
 }}
 if(len>sizeof queue-used){failed=6;return;}
 while(len--){queue[(first+used)%sizeof queue]=*p++;used++;}
}
static err_t receive_data(void *u,struct tcp_pcb *pcb,struct pbuf *p,err_t err){
 if(!p){finished=1;return ERR_OK;}
 if(p->tot_len>sizeof queue-used)return ERR_MEM;
 for(struct pbuf *q=p;q&&!failed;q=q->next)consume(q->payload,q->len);
 tcp_recved(pcb,p->tot_len);pbuf_free(p);activity=mftb();return ERR_OK;
}
static void lost(void *u,err_t err){conn=NULL;if(!finished)failed=5;}
static err_t connected(void *u,struct tcp_pcb *pcb,err_t err){
 if(err!=ERR_OK||tcp_write(pcb,request,strlen(request),TCP_WRITE_FLAG_COPY)!=ERR_OK)failed=5;
 else tcp_output(pcb);
 return ERR_OK;
}
static void pump(void){
 if(!online||failed)return;
 if(!finished&&used<sizeof queue-16384)network_poll();
 usb_do_poll();struct controller_data_s pad={0};
 if(get_controller_data(&pad,0)&&pad.b)failed=7;
 if(!finished&&!used&&tb_diff_msec(mftb(),activity)>15000)failed=5;
}
static void load_net(plm_buffer_t *b,void *u){
 while(!finished&&!failed&&used<16384){
 pump();if(tb_diff_msec(mftb(),activity)>15000)failed=5;
 }
 if(failed||(!used&&finished)){plm_buffer_signal_end(b);return;}
 unsigned n=used>32768?32768:used;
 while(n){
 unsigned k=sizeof queue-first;if(k>n)k=n;
 plm_buffer_write(b,queue+first,k);first=(first+k)%sizeof queue;n-=k;used-=k;
 }
}
static int run_movie(plm_t *m);
static int stream(FILE *fp){
 char url[420];ip_addr_t ip;unsigned port;
 int ok=fgets(url,sizeof url,fp)&&parse_url(url,&ip,&port);fclose(fp);
 if(!ok)return 3;
 console_clrscr();printf("CINE360  /  Ethernet - DHCP\n");
 if(!ready)ready=network_init()==NETWORK_INIT_SUCCESS?1:-1;
 if(ready<0)return 4;
 printf("HTTP  /  Conectando...  B para cancelar\n");
 conn=tcp_new();if(!conn)return 5;
 headlen=used=first=headers=finished=failed=0;online=1;activity=mftb();
 tcp_err(conn,lost);tcp_recv(conn,receive_data);
 if(tcp_connect(conn,&ip,port,connected)!=ERR_OK)failed=5;
 while(!failed&&!finished&&used<65536){pump();if(tb_diff_msec(mftb(),activity)>15000)failed=5;}
 int result=6;
 if(!failed&&headers&&used>=4&&!memcmp(queue,"\x00\x00\x01\xba",4)){
 plm_buffer_t *b=plm_buffer_create_with_capacity(131072);
 plm_buffer_set_load_callback(b,load_net,NULL);
 result=run_movie(plm_create_with_buffer(b,1));
 }
 if(conn){tcp_err(conn,NULL);tcp_recv(conn,NULL);tcp_abort(conn);conn=NULL;}
 online=0;return failed==7?0:failed?failed:result;
}

