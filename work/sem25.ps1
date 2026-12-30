$ErrorActionPreference='Stop'
if(!(Test-Path work/sem25)){New-Item work/sem25 -ItemType Directory|Out-Null}
foreach($f in 'main.c','ffbridge.c','q.c','imports.S','macros.inc','link.x','js.o','duk.o','checkimports.js','ppc9.js'){Copy-Item "work/title25/$f" work/sem25 -Force}
(Get-Content work/title25/xex.toml -Raw).Replace('0x434E4F01','0x434E4F02')|Set-Content work/sem25/xex.toml
$s=Get-Content work/title25/main.c -Raw
$s=$s.Substring(0,$s.IndexOf('static void log6(const char *line){'))+"static void log6(const char *line){(void)line;}`n"+$s.Substring($s.IndexOf('static void simple6(void)'))
$s=$s.Substring(0,$s.IndexOf(' log6("01 Cine360'))+" int choice=welcome25();`n"+$s.Substring($s.IndexOf(' if(choice==2)'))
$s.Replace('u"Cine360 0.25"','u"Cine360 0.25 sem log"')|Set-Content work/sem25/main.c
(Get-Content work/x25.ps1 -Raw).Replace('work/title25','work/sem25').Replace('-DNDEBUG','-DNDEBUG -I../title25')|Set-Content work/sem25/build.ps1
./work/sem25/build.ps1
