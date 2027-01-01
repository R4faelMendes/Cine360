param([switch]$CheckApi,[switch]$CheckStream,[switch]$CheckHD,[switch]$CheckWeb,[switch]$CheckNew)
$ccFlags=@()
$extra=@()
$out='default.xex'
if($CheckHD){
 $ccFlags=@('-DCINE_HD_CHECK')
 New-Item work/bench40 -ItemType Directory -Force |Out-Null
 $out='../bench40/default.xex'
 $ff=if(Test-Path work/package/ffmpeg.exe){'./work/package/ffmpeg.exe'}else{'ffmpeg'}
 foreach($h in 1080,720,'Wide','Crop'){
  $size=if($h -eq 1080){'1920x1080:rate=24'}elseif($h -eq 'Wide'){'1728x720:rate=24'}elseif($h -eq 'Crop'){'854x480:rate=30'}else{'1280x720:rate=60'}
  & $ff -loglevel error -y -f lavfi -i "testsrc2=size=$size" -t 4 -c:v libx264 -threads 3 -preset veryfast -b:v 2600k -pix_fmt yuv420p -an -f mpegts "work/bench40/test$h.ts"
  if($LASTEXITCODE){throw 'fixture'}
 }
 & $ff -loglevel error -y -f lavfi -i testsrc2=size=1920x1080:rate=30 -f lavfi -i "sine=frequency=440:sample_rate=24000,pan=5.1|FC=c0" -t 4 -c:v libx264 -threads 3 -preset veryfast -b:v 2600k -pix_fmt yuv420p -c:a aac -b:a 128k -f mpegts work/bench40/av.ts
 if($LASTEXITCODE){throw 'audio fixture'}
 & $ff -loglevel error -y -f lavfi -i testsrc2=size=854x480:rate=24 -f lavfi -i "sine=frequency=440:sample_rate=48000" -t 12 -c:v libx264 -threads 3 -preset veryfast -b:v 3200k -pix_fmt yuv420p -c:a aac -metadata:s:a:0 language=por -movflags +faststart work/bench40/diagnostic.mp4
 if($LASTEXITCODE){throw 'MP4 fixture'}
 $extra=@('fixtures34.o')
}elseif($CheckStream){
 $ccFlags=@('-DCINE_STREAM_CHECK')
 New-Item work/stream40 -ItemType Directory -Force|Out-Null
 $out='../stream40/default.xex'
}elseif($CheckNew){
 $ccFlags=@('-DCINE_API_CHECK','-DCINE_NEW_CHECK')
 New-Item work/new40/cache -ItemType Directory -Force|Out-Null
 $out='../new40/default.xex'
}elseif($CheckWeb){
 $ccFlags=@('-DCINE_API_CHECK','-DCINE_WEB_CHECK')
 New-Item work/webcheck40/cache -ItemType Directory -Force|Out-Null
 $out='../webcheck40/default.xex'
}elseif($CheckApi){
 $ccFlags=@('-DCINE_API_CHECK')
 New-Item work/api40 -ItemType Directory -Force|Out-Null
 $out='../api40/default.xex'
}
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$xl=(Resolve-Path work/forge/target/debug/xex-link.exe).Path
$gcc=(Resolve-Path work/usr/local/xenon/lib/gcc/xenon/16.2.0/32/libgcc.a).Path
Push-Location work/title40
try{
if($CheckHD){
 & $z cc -target powerpc-linux-musl -c fixtures34.S -o fixtures34.o
 if($LASTEXITCODE){throw 'fixtures34.S'}
}
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ff34 @ccFlags -g0 -S main.c -o main29.s
if($LASTEXITCODE){throw "main.c"}
node cr29.js
if($LASTEXITCODE){throw "cr29"}
& $z cc -target powerpc-linux-musl -c inline29.s -o main.c.o
if($LASTEXITCODE){throw "inline29.s"}
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ff34 @ccFlags -g0 -S io31.c -o worker31.s
if($LASTEXITCODE){throw "io31.c"}
node cr29.js worker31.s jobs31.s
if($LASTEXITCODE){throw "cr29"}
& $z cc -target powerpc-linux-musl -c jobs31.s -o io31.c.o
if($LASTEXITCODE){throw "jobs31.s"}
& $z cc -target powerpc-linux-musl -maltivec -std=gnu11 -fno-stack-protector -Wall -Wextra -Werror -fno-pic -O3 -c vmx34.c -o vmx34.c.o
if($LASTEXITCODE){throw "vmx34.c"}
foreach($src in "ffbridge.c","threads34.c","imports.S"){
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -I../ff34 -c $src -o "$src.o"
if($LASTEXITCODE){throw $src}
}
if($LASTEXITCODE){throw "compile/link"}
& $z ld.lld -m elf32ppc --gc-sections "--defsym=__gmtime64=gmtime" "--defsym=__localtime64=localtime" "--defsym=__mktime64=mktime" "-Map=ff9.map" -T link.x main.c.o @extra io31.c.o ffbridge.c.o threads34.c.o vmx34.c.o imports.S.o ../ff34.a -lm ../avc.a ../bear.a ../aac.a -L../usr/local/xenon/xenon/lib/32 -lm -lc -lnosys $gcc -o cine.elf
if($LASTEXITCODE){throw "compile/link"}
node ppc9.js
if($LASTEXITCODE){throw "ppc"}
& $xl cine.elf $out --manifest xex.toml
if($LASTEXITCODE){throw "XEX build"}; node checkimports.js $out; if($LASTEXITCODE){throw "imports"}; & $xl imports $out
}finally{Pop-Location}
