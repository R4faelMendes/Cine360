$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$files=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName.Replace('\','/')
$files | Set-Content work/bear.rsp -Encoding ascii
& $z cc -target powerpc-linux-musl -std=gnu11 -ffunction-sections -fdata-sections -fno-stack-protector -fno-pic -O2 -DBR_USE_URANDOM=0 -DBR_USE_UNIX_TIME=0 "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" -c $files -o work/title8/bear.o 2>work/bear.log
Get-Content work/bear.log -First 4





