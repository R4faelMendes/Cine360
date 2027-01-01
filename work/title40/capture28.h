// Only enabled by a marker next to the XEX. Capture the first catalog screen, before
// any selection or playback. Never read system buffers or video content.
static void capture28(void){
 U flag=CreateFileA("game:\\captura.txt",0x80000000,1,0,3,128,0);
 if(!flag||flag==~0u)return;
 NtClose(flag);
 Screen28 *s=&video28;
 if(!s->frames||s->guide)return;
 // The menu is drawn at 1920x1080 even if Xenia exposes a 720p surface.
 static unsigned char bmp[54+1920*1080*3]={
  'B','M',0x36,0xec,0x5e,0,0,0,0,0,54,0,0,0,40,0,0,0,
  128,7,0,0,56,4,0,0,1,0,24,0
 };
 for(U j=0;j<1080;j++)for(U i=0;i<1920;i++){
  U pixel=full30[j][i];
  unsigned char *p=bmp+54+((1079-j)*1920+i)*3;
  p[0]=pixel>>16;p[1]=pixel>>8;p[2]=pixel;
 }
 U h=output28(opening40?"Cine360-Carregando.bmp":section30==LATER40?"Cine360-Lista.bmp":detail?"Cine360-Episodios.bmp":section30==4?"Cine360-Historico.bmp":"Cine360-040.bmp",2);
 if(!h||h==~0u){log6("28 Captura indisponivel\r\n");return;}
 U io[2]={0};int64_t pos=0;
 int ok=!NtWriteFile(h,0,0,0,io,bmp,sizeof bmp,&pos)&&io[1]==sizeof bmp;
 NtClose(h);log6(ok?"28 Captura do menu salva\r\n":"28 Erro na captura\r\n");
}
