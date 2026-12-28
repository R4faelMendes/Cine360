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
static int open_http(char *url){
 ip_addr_t ip;unsigned port;
 if(!strncmp(url,"https://",8))return 9;
 if(!parse_url(url,&ip,&port))return 3;
 if(!ready){console_clrscr();printf("Ethernet / DHCP\n");ready=network_init()==NETWORK_INIT_SUCCESS?1:-1;}
 if(ready<0)return 4;
 conn=tcp_new();if(!conn)return 5;
 headlen=used=first=headers=finished=failed=0;online=1;activity=mftb();
 tcp_err(conn,lost);tcp_recv(conn,receive_data);
 if(tcp_connect(conn,&ip,port,connected)!=ERR_OK)failed=5;
 while(!failed&&!finished&&used<65536){pump();if(tb_diff_msec(mftb(),activity)>15000)failed=5;}
 return failed?failed:!headers?6:0;
}
static void stop_http(void){
 if(conn){tcp_err(conn,NULL);tcp_recv(conn,NULL);tcp_abort(conn);conn=NULL;}
 online=0;
}
static int collect(unsigned char *data,unsigned cap,unsigned *len){
 *len=0;
 while(!failed&&(!finished||used)){
 pump();
 if(used>cap-*len)return 10;
 while(used){unsigned k=sizeof queue-first;if(k>used)k=used;
 memcpy(data+*len,queue+first,k);*len+=k;first=(first+k)%sizeof queue;used-=k;}
 }
 return failed;
}
static int present(unsigned char *pic,unsigned w,unsigned h,unsigned delay){
 static uint64_t last;
 if(delay<10000||delay>200000)delay=40000;
 do{usb_do_poll();struct controller_data_s pad={0};
 if(get_controller_data(&pad,0)&&pad.b)return 1;
 }while(tb_diff_usec(mftb(),last)<delay);
 last=mftb();
 plm_frame_t v={0};v.width=w;v.height=h;
 v.y.width=w;v.y.height=h;v.y.data=pic;
 v.cb.width=v.cr.width=w/2;v.cb.height=v.cr.height=h/2;
 v.cb.data=pic+w*h;v.cr.data=v.cb.data+w*h/4;
 video(NULL,&v,NULL);return 0;
}
static int playlist(char *base,char *list,int net){
 if(strncmp(list,"#EXTM3U",7)||!strstr(list,"#EXT-X-ENDLIST")||strstr(list,"#EXT-X-KEY")||
 strstr(list,"#EXT-X-STREAM-INF")||strstr(list,"#EXT-X-MAP")||strstr(list,"#EXT-X-BYTERANGE"))return 10;
 char *slash=strrchr(base,'/');if(!slash)return 10;
 unsigned prefix=slash-base+1;
 unsigned cap=8*1024*1024;unsigned char *data=malloc(cap+64);if(!data)return 10;
 int r=0,n=0;
 while(*list&&!r){
 char *part=list;list+=strcspn(list,"\r\n");
 if(*list)*list++=0;
 if(!*part||*part=='#')continue;
 if(strpbrk(part,"\\:/?#")||strstr(part,"..")||prefix+strlen(part)>398){r=10;break;}
 char loc[420];memcpy(loc,base,prefix);strcpy(loc+prefix,part);unsigned len=0;
 if(net){r=open_http(loc);if(!r)r=collect(data,cap,&len);stop_http();}
 else{FILE *f=fopen(loc,"rb");if(!f){r=1;break;}len=fread(data,1,cap+1,f);fclose(f);if(len>cap)r=10;}
 if(!r){memset(data+len,0,32);r=ts_video(data,len);n++;}
 }
 free(data);return r?r:n?0:10;
}
static int stream(FILE *fp){
 char url[420];int ok=fgets(url,sizeof url,fp)!=NULL;fclose(fp);if(!ok)return 3;
 int r=open_http(url);
 if(r){stop_http();return r;}
 if(used>=4&&!memcmp(queue,"\x00\x00\x01\xba",4)){
 plm_buffer_t *b=plm_buffer_create_with_capacity(131072);
 plm_buffer_set_load_callback(b,load_net,NULL);r=run_movie(plm_create_with_buffer(b,1));
 if(failed)r=failed;stop_http();return r;
 }
 int hls=used>=7&&!memcmp(queue,"#EXTM3U",7);
 if(!hls&&(used<8||memcmp(queue+4,"ftyp",4))){stop_http();return 6;}
 unsigned cap=hls?65536:32*1024*1024,len=0;
 unsigned char *data=malloc(cap+1);r=data?collect(data,cap,&len):10;stop_http();
 if(!r){data[len]=0;Media src={NULL,data,len};r=hls?playlist(url,(char*)data,1):mp4_video(&src);}
 free(data);return r;
}
static int local_av(FILE *f,char *path,int list){
 int r=8;
 if(list){
 char *data=malloc(65537);if(data){size_t n=fread(data,1,65536,f);data[n]=0;r=playlist(path,data,0);free(data);}
 }else if(!fseek(f,0,SEEK_END)){
 long n=ftell(f);if(n>0){Media src={f,NULL,(size_t)n};r=mp4_video(&src);}
 }
 fclose(f);return r;
}
