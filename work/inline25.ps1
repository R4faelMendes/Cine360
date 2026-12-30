$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$p='work/title25/js.s'
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -D_GNU_SOURCE -D__STDC_NO_ATOMICS__=1 -ffunction-sections -fdata-sections -fno-builtin -Os -fno-inline -fno-jump-tables '-DCONFIG_VERSION="2025-09-13"' -w -S work/quickjs-2025-09-13/quickjs.c -o $p
if($LASTEXITCODE){throw 'asm'}
$t=[regex]::Replace([IO.File]::ReadAllText((Resolve-Path $p)), 'mcrf (\d), (\d)',{param($m)
$a=4*[int]$m.Groups[1].Value;$b=4*[int]$m.Groups[2].Value
(0..3 | ForEach-Object {"cror $($a+$_), $($b+$_), $($b+$_)"}) -join "`n`t"
})
[IO.File]::WriteAllText((Resolve-Path $p),$t)
& $z cc -target powerpc-linux-musl -c $p -o work/title25/js.o














