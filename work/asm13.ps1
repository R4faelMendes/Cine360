$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -target powerpc-linux-musl -std=gnu11 -fno-stack-protector -DNDEBUG -ffunction-sections -fdata-sections -fno-builtin -fno-pic -Os -Iwork/title13/duk -S work/title13/duk/duktape.c -o work/title13/duk.s 2>work/duk.log
if($LASTEXITCODE){Get-Content work/duk.log -First 12}


