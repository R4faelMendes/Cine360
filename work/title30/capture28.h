// Only enabled by a marker next to the XEX. Capture the first catalog screen, before
// any selection or playback. Never read system buffers or video content.
static void capture28(void){
 U flag=CreateFileA("game:\\captura.txt",0x80000000,1,0,3,128,0);
 if(!flag||flag==~0u)return;
 NtClose(flag);
 Screen28 *s=&video28;
 if(!s->frames||s->guide)return;
 VideoPtr28 front=s->page[s->back^1];
 static unsigned char bmp[54+1280*720*3]={
  'B','M',0x36,0x30,0x2a,0,0,0,0,0,54,0,0,0,40,0,0,0,
  0,5,0,0,208,2,0,0,1,0,24,0
 };
 for(U j=0;j<720;j++){
  U y=(j*s->h+360)/720;
  for(U i=0;i<1280;i++){
   U x=(i*s->w+640)/1280;
   U offset=((y/32)*(s->pitch/32)+x/32)*1024;
   U pos=(y%32/2)*64+((x%32/4)*8)+(y%2)*4+x%4;
   U pixel=front[offset+(pos^((y&8)<<2))];
   unsigned char *p=bmp+54+((719-j)*1280+i)*3;
   p[0]=pixel>>24;p[1]=pixel>>16;p[2]=pixel>>8;
  }
 }
 U h=output28("Cine360-030.bmp",2);
 if(!h||h==~0u){log6("28 Captura indisponivel\r\n");return;}
 U io[2]={0};int64_t pos=0;
 int ok=!NtWriteFile(h,0,0,0,io,bmp,sizeof bmp,&pos)&&io[1]==sizeof bmp;
 NtClose(h);log6(ok?"28 Captura do menu salva\r\n":"28 Erro na captura\r\n");
}
