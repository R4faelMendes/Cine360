$z=(Get-ChildItem work -Filter zig.exe -Recurse).FullName
& $z cc -target wasm32-freestanding -DPREVIEW -Oz -nostdlib '-Wl,--no-entry' '-Wl,--export=draw' '-Wl,--export=key' outputs/Cine360/source/main.c -o work/ui.wasm
& $z cc -target powerpc-linux-musl -std=gnu11 -DXENON -O2 -fno-pic -fno-stack-protector -Iwork/usr/local/xenon/usr/include -c outputs/Cine360/source/main.c -o work/main.o
