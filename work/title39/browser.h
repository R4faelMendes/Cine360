#include "jsview11.h"
static int portal10(int idx){
 static const char sample[]="<title>JavaScript  /  Cine360</title><p>Pressione X para baixar um segmento via fetch e MediaSource. Depois, pressione A para reproduzir o primeiro segmento do teste online da Apple.</p>";
 int r=parse10("https://devstreaming-cdn.apple.com/",sample);if(r)return r;
 if(idx<0)web10.scripts=1;
 if(idx>=0){
 web10.n=0;add(web10.title,"MegaFlix");
 add(web10.body,"Escolha o provedor com A. Na p\u00e1gina, pressione X para testar scripts. GET limitado ao mesmo domínio.");
 const char *labels[]={"Vídeo","Vidhigh","Lulustream","Vidara","Playmate","UPNS","Upbolt","Filemoon","Jodwish","Vidnest"};
 for(int i=0;i<MAX_BR17;i++){
 char *s=providers[idx][i];if(!*s)break;
 int id=source17(s),direct=supported6(s);if(!id&&!direct)continue;
 Link10 *a=&web10.links[web10.n++];a->kind=direct?'v':'a';add(a->url,s);add(a->label,direct?"MP4 / HLS":labels[id]);
 } if(!web10.n)add(web10.body,"Nenhum provedor disponível.");
 }
 web10.url[0]=0;return 0;
}
static void screen10(int sel,int off,const char *msg){
 rect5(0,0,640,360,BG5);rect5(0,0,640,48,0x241f19);
 text5(20,9,2,GREEN5,"WEB",3);text5(90,16,1,WHITE5,*web10.title?web10.title:"Cine360",60);
 char host[72]={0};if(*web10.url)copy5(host,web10.url+8,71,'/');
 text5(20,56,1,GREEN5,*host?host:"Cine360  /  Início",70);
 const char *s=web10.body;for(int i=0;i<off&&*s;i++)letter5(&s);
 for(int j=0;j<5&&*s;j++)s=text5(20,79+j*17,1,SOFT5,s,74);
 if(!web10.n)text5(20,183,1,WHITE5,web10.scripts?"X  Testar QuickJS":"Sem links compatíveis.",73);
 for(int i=sel/4*4;i<web10.n&&i<sel/4*4+4;i++){
 int y=171+i%4*30;Link10 *l=&web10.links[i];char name[55];if(l->kind=='m')add(name,"Memória local");else copy5(name,l->url+8,sizeof name,'/');
 rect5(18,y,604,27,i==sel?0x443b31:0x28221d);
 text5(26,y+5,1,i==sel?GREEN5:SOFT5,(l->kind=='v'||l->kind=='m')?"VIDEO":l->kind=='f'?"QUADRO":"LINK",7);
 text5(92,y+5,1,WHITE5,*l->label?l->label:name,37);text5(400,y+5,1,MUTED5,name,26);
 }
 text5(20,297,1,GREEN5,msg,73);
 text5(20,329,1,SOFT5,"A Abrir   X QuickJS   Setas Navegar   Y Atualizar   B Voltar",74);flip();
}
static void browser10(int idx){
 static char history[6][512];int at=0,sel=0,off=0;char msg[96]={0};
 history[0][0]=0;U prev=keys();int load=1;
 for(;;){
 if(load){
 screen10(0,0,"Carregando...");
 int r=at?fetch10(history[at]):portal10(idx);
 if(r){memset(&web10,0,sizeof web10);if(r==18)num(add(msg,"Servidor indisponível. HTTP "),http12);else num(add(msg,"Falha na página. Código "),r);}
 else *msg=0;
 load=sel=off=0;prev=keys();
 }
 screen10(sel,off,msg);
 U a=0;while(!a){pause_ms(16);U k=keys();a=k&~prev;prev=k;}
 if(a&0x2000){if(!at)break;at--;load=1;}
 else if(a&0x8000)load=1;
 else if(a&0x4000){
 if(!at&&idx>=0){add(msg,"Abra um provedor com A.");continue;}
 char out[512]={0};
 screen10(sel,off,"QuickJS: carregando dados...");
#ifndef TEST_TRANSPORT
 log6("40 Inicio JS Web\r\n");
#endif
 if(web10.n&&web10.links[0].kind=='m')web10.n=0;
 int r=trial11(history[at],!at&&idx<0,out);if(at)event12("QuickJS result",r);
#ifndef TEST_TRANSPORT
 log6((r==1||r==3)?"41 JS encontrou video\r\n":"42 JS sem video\r\n");
#endif
 if(r==3){web10.n=1;sel=0;web10.links[0].kind='m';add(web10.links[0].label,"MediaSource MPEG-TS");web10.links[0].url[0]=0;add(msg,"Segmento pronto. Pressione A para reproduzir.");}
 else if(r==1){
 int i=0;for(;i<web10.n;i++)if(!memcmp(web10.links[i].url,out,strlen(out)+1))break;
 if(i>=25)i=24;if(i==web10.n)web10.n++;
 Link10 *l=&web10.links[i];l->kind='v';add(l->url,out);add(l->label,"JavaScript");sel=i;
 add(msg,"Link encontrado. Pressione A para abrir.");
 }else add(msg,r==-5?"Falha no módulo da página.":r==-4?"Falha ao carregar a página.":r==-3?"Script incompatível ou função do navegador ausente.":r==-2?"Nenhum script compatível nesta página.":r==0?"Scripts sem fonte MP4 ou HLS.":"Limite do motor JavaScript ou falha de execução.");
 prev=keys();
 }

 else if(a&4)off=off>=296?off-296:0;
 else if(a&8){const char *s=web10.body;int n=0;while(*s){letter5(&s);n++;}if(off+370<n)off+=296;}
 else if(web10.n){
 if(a&3)sel=(sel+(a&1?web10.n-1:1))%web10.n;
 if(a&0x1000){
 Link10 *l=&web10.links[sel];
 if(l->kind=='v'||l->kind=='m'){
 screen10(sel,off,"Abrindo vídeo...");
 int r=l->kind=='m'?play13():play_url6(l->url);
 if(r)num(add(msg,"Falha no vídeo. Código "),r);else add(msg,"Reprodução encerrada.");
 prev=keys();
 }else if(at<5){add(history[++at],l->url);load=1;}
 else add(msg,"Limite de páginas. Use B para voltar.");
 }}
 }
}





