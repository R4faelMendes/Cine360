$ErrorActionPreference='Stop'
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$gcc=(Resolve-Path work/usr/local/xenon/lib/gcc/xenon/16.2.0/32/libgcc.a).Path
$xl=(Resolve-Path work/forge/target/debug/xex-link.exe).Path
New-Item work/cores42 -ItemType Directory -Force|Out-Null
Push-Location work/cores42
try{
foreach($src in 'colors28.c','imports.S'){
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -Wall -Wextra -Werror -ffunction-sections -fdata-sections -fno-builtin -fno-pic -O2 -c "../title42/$src" -o "$src.o"
if($LASTEXITCODE){throw $src}
}
& $z ld.lld -m elf32ppc --gc-sections -T ../title42/link.x "-Map=ff9.map" colors28.c.o imports.S.o $gcc -o cine.elf
if($LASTEXITCODE){throw 'link'}
node ../title42/ppc9.js
if($LASTEXITCODE){throw 'ppc'}
& $xl cine.elf default.xex --manifest ../title42/cores28.toml
if($LASTEXITCODE){throw 'XEX'}
node ../title42/checkimports.js default.xex
if($LASTEXITCODE){throw 'imports'}
}finally{Pop-Location}
