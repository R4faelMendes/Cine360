param([switch]$CheckApi,[switch]$CheckStream)
$ccFlags=@()
$out='default.xex'
if($CheckStream){
 $ccFlags=@('-DCINE_STREAM_CHECK')
 New-Item work/stream33 -ItemType Directory -Force|Out-Null
 $out='../stream33/default.xex'
}elseif($CheckApi){
 $ccFlags=@('-DCINE_API_CHECK')
 New-Item work/api33 -ItemType Directory -Force|Out-Null
 $out='../api33/default.xex'
}
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$xl=(Resolve-Path work/forge/target/debug/xex-link.exe).Path
$gcc=(Resolve-Path work/usr/local/xenon/lib/gcc/xenon/16.2.0/32/libgcc.a).Path
Push-Location work/title33
try{
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ffmpeg-7.1.5 @ccFlags -g0 -S main.c -o main29.s
if($LASTEXITCODE){throw "main.c"}
node cr29.js
if($LASTEXITCODE){throw "cr29"}
& $z cc -target powerpc-linux-musl -c inline29.s -o main.c.o
if($LASTEXITCODE){throw "inline29.s"}
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ffmpeg-7.1.5 @ccFlags -g0 -S io31.c -o worker31.s
if($LASTEXITCODE){throw "io31.c"}
node cr29.js worker31.s jobs31.s
if($LASTEXITCODE){throw "cr29"}
& $z cc -target powerpc-linux-musl -c jobs31.s -o io31.c.o
if($LASTEXITCODE){throw "jobs31.s"}
foreach($src in "q.c","ffbridge.c","imports.S"){
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ffmpeg-7.1.5 -c $src -o "$src.o"
if($LASTEXITCODE){throw $src}
}
if($LASTEXITCODE){throw "compile/link"}
& $z ld.lld -m elf32ppc --gc-sections "--defsym=__gmtime64=gmtime" "--defsym=__localtime64=localtime" "--defsym=__mktime64=mktime" "-Map=ff9.map" -T link.x main.c.o io31.c.o q.c.o js.o ../classic11.a ffbridge.c.o imports.S.o ../ff9.a duk.o -lm ../avc.a ../bear.a ../aac.a -L../usr/local/xenon/xenon/lib/32 -lm -lc -lnosys $gcc -o cine.elf
if($LASTEXITCODE){throw "compile/link"}
node ppc9.js
if($LASTEXITCODE){throw "ppc"}
& $xl cine.elf $out --manifest xex.toml
if($LASTEXITCODE){throw "XEX build"}; node checkimports.js $out; if($LASTEXITCODE){throw "imports"}; & $xl imports $out
}finally{Pop-Location}
