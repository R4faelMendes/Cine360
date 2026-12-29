param([switch]$pc)
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
Push-Location work/quickjs-2025-09-13
$target=if($pc){'x86_64-windows-gnu'}else{'powerpc-linux-musl'}
$out=if($pc){'classicpc11'}else{'classic11'}
& $z build-lib -target $target -O ReleaseFast -lc "-femit-bin=../$out.a" -I. -cflags -std=gnu11 -fno-stack-protector -DNDEBUG -D_GNU_SOURCE -D__STDC_NO_ATOMICS__=1 -ffunction-sections -fdata-sections -fno-builtin -Os -fno-inline -fno-jump-tables '-DCONFIG_VERSION="2025-09-13"' -w -- cutils.c dtoa.c libregexp.c libunicode.c quickjs.c 2>"../$out.log"
Pop-Location
Get-Content "work/$out.log" -First 12



