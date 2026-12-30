$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$p='work/title25/duk.s'
$t=[regex]::Replace([IO.File]::ReadAllText((Resolve-Path $p)), 'mcrf (\d), (\d)',{param($m)
$a=4*[int]$m.Groups[1].Value;$b=4*[int]$m.Groups[2].Value
(0..3 | ForEach-Object {"cror $($a+$_), $($b+$_), $($b+$_)"}) -join "`n`t"
})
[IO.File]::WriteAllText((Resolve-Path $p),$t)
& $z cc -target powerpc-linux-musl -c $p -o work/title25/duk.o













