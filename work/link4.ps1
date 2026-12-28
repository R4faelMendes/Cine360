$ErrorActionPreference='Stop'
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$x='work/usr/local/xenon'
& $z ld.lld -m elf32ppc -T work/app.lds -u _start -n -s work/main.o work/aacobj/bits.o work/objs/h264bsd_byte_stream.o "-L$x/usr/lib" "-L$x/xenon/lib/32" "-L$x/lib/gcc/xenon/16.2.0/32" -lfat work/libfixed.a -lm -lc -lgcc '-Map=work/app.map' -o work/linked.elf
if ($LASTEXITCODE -eq 0){node work/elf4.js}





