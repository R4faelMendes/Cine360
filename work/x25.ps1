$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$xl=(Resolve-Path work/forge/target/debug/xex-link.exe).Path
$gcc=(Resolve-Path work/usr/local/xenon/lib/gcc/xenon/16.2.0/32/libgcc.a).Path
Push-Location work/title25
try{
foreach($src in "main.c","q.c","ffbridge.c","imports.S"){
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra   -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ffmpeg-7.1.5 -c $src -o "$src.o"
if($LASTEXITCODE){throw $src}
}
if($LASTEXITCODE){return}
& $z ld.lld -m elf32ppc --gc-sections "--defsym=__gmtime64=gmtime" "--defsym=__localtime64=localtime" "--defsym=__mktime64=mktime" "-Map=ff9.map" -T link.x main.c.o q.c.o js.o ../classic11.a ffbridge.c.o imports.S.o ../ff9.a duk.o -lm ../display/target/powerpc-unknown-linux-gnu/release/libcinevideo.a ../avc.a ../bear.a ../aac.a -L../usr/local/xenon/xenon/lib/32 -lm -lc -lnosys $gcc -o cine.elf
if($LASTEXITCODE){return}
node ppc9.js
if($LASTEXITCODE){throw "ppc"}
& $xl cine.elf default.xex --manifest xex.toml
if($LASTEXITCODE){throw "XEX build"}; node checkimports.js default.xex; if($LASTEXITCODE){throw "imports"}; & $xl imports default.xex
}finally{Pop-Location}


























