// Only enabled by a marker next to the XEX. Capture the first catalog screen, before
// any selection or playback. Never read system buffers or video content.
static void capture28(void){
 U flag=CreateFileA("game:\\captura.txt",0x80000000,1,0,3,128,0);
 if(!flag||flag==~0u)return;
 NtClose(flag);
 Screen28 *s=&video28;
 if(!s->frames||s->guide)return;
 VideoPtr28 front=s->page[s->back^1];
 static unsigned char bmp[54+640*360*3]={
  'B','M',0x36,0x8c,0x0a,0,0,0,0,0,54,0,0,0,40,0,0,0,
  128,2,0,0,104,1,0,0,1,0,24,0
 };
 for(U j=0;j<360;j++){
  U y=(j*s->h+180)/360;
  for(U i=0;i<640;i++){
   U x=(i*s->w+320)/640;
   U offset=((y/32)*(s->pitch/32)+x/32)*1024;
   U pos=(y%32/2)*64+((x%32/4)*8)+(y%2)*4+x%4;
   U pixel=front[offset+(pos^((y&8)<<2))];
   unsigned char *p=bmp+54+((359-j)*640+i)*3;
   p[0]=pixel>>24;p[1]=pixel>>16;p[2]=pixel>>8;
  }
 }
 U h=output28("Cine360-029.bmp",2);
 if(!h||h==~0u){log6("28 Captura indisponivel\r\n");return;}
 U io[2]={0};int64_t pos=0;
 int ok=!NtWriteFile(h,0,0,0,io,bmp,sizeof bmp,&pos)&&io[1]==sizeof bmp;
 NtClose(h);log6(ok?"28 Captura do menu salva\r\n":"28 Erro na captura\r\n");
}
