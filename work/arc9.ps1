param([switch]$pc)
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
Push-Location work/ffmpeg-7.1.5
$target=if($pc){'x86_64-windows-gnu'}else{'powerpc-linux-musl'}
$out=if($pc){'pc9'}else{'ff9'}
$files=Get-Content list9.txt
& $z build-lib -target $target -O ReleaseFast -lc "-femit-bin=../$out.a" -I. -cflags -std=gnu11 -fno-stack-protector -DNDEBUG -DHAVE_AV_CONFIG_H -DBUILDING_avcodec -D_ISOC99_SOURCE -D_FILE_OFFSET_BITS=64 -ffunction-sections -fdata-sections -fno-builtin -O2 -w -- @files 2>"../$out.log"
Pop-Location
Get-Content "work/$out.log" -First 8
