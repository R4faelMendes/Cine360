$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
Invoke-Expression (Get-Content work/aac.ps1)[1]
foreach($lib in 'aac','avc','bear'){
 $opts=@()
 if($lib -eq 'aac'){$files=(Get-ChildItem work/faad/libfaad/*.c).FullName;$opts=$flags+@('-DWORDS_BIGENDIAN','-Iwork/faad/include','-Iwork/faad/libfaad')}
 if($lib -eq 'avc'){$files=(Get-ChildItem work/title25/avc/*.c).FullName}
 if($lib -eq 'bear'){$files=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName;$opts=@('-DBR_USE_URANDOM=0','-DBR_USE_UNIX_TIME=0','-Iwork/bearssl-0.6/inc','-Iwork/bearssl-0.6/src')}
 $files.Replace('\','/') | Set-Content work/deps9.rsp -Encoding ascii
 & $z build-lib -target powerpc-linux-musl -O ReleaseFast -lc "-femit-bin=work/$lib.a" -cflags -std=gnu11 -fno-stack-protector -DNDEBUG -ffunction-sections -fdata-sections -O2 -w @opts -- "@work/deps9.rsp" 2>"work/$lib-9.log"
 if($LASTEXITCODE){Get-Content "work/$lib-9.log" -First 5;throw $lib}
}













