$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
Push-Location work/objs
$files=(Get-ChildItem ../title8/avc/*.c).FullName
& $z cc -target powerpc-linux-musl -std=gnu11 -O2 -fno-pic -fno-stack-protector -DNDEBUG -c $files
Pop-Location




