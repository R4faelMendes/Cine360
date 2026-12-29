$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$flags=@('-O2','-DNDEBUG','-DPACKAGE_VERSION="FAAD2"','-DLC_ONLY_DECODER','-DDISABLE_SBR','-DHAVE_STDINT_H=1','-DHAVE_INTTYPES_H=1','-DHAVE_STRING_H=1','-DHAVE_LRINTF=1','-DHAVE_SYS_TYPES_H=1','-DFIXED_POINT','-DFAAD2_BUILD')
$files=(Get-ChildItem work/faad/libfaad/*.c).FullName
Push-Location work/aacobj
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-pic -fno-stack-protector -DWORDS_BIGENDIAN -I../faad/include -I../faad/libfaad @flags -c $files 2> ../faad.log
Pop-Location
Get-Content work/faad.log -First 8




