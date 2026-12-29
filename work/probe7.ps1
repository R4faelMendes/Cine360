$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$xl=(Resolve-Path work/forge/target/debug/xex-link.exe).Path
$gcc=(Resolve-Path work/usr/local/xenon/lib/gcc/xenon/16.2.0/32/libgcc.a).Path
Push-Location work/title8
try{
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -I../bearssl-0.6/inc -c probe.c imports.S -o app.o
if($LASTEXITCODE){return}
& $z ld.lld -m elf32ppc --gc-sections -T link.x app.o duk.o -lm ../display/target/powerpc-unknown-linux-gnu/release/libcinevideo.a ../objs/h264bsd_byte_stream.o bear.o ../aacobj/bits.o -L../usr/local/xenon/xenon/lib/32 -lm -lc -lnosys $gcc "-Map=cine.map" -o cine.elf
if($LASTEXITCODE){return}
& $xl cine.elf ../probe7/default.xex --manifest xex.toml
if(!$LASTEXITCODE){& $xl imports ../probe7/default.xex}
}finally{Pop-Location}









