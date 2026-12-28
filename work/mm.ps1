$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$files=(Get-ChildItem work/title5/avc/*.c).FullName+(Get-ChildItem work/faad/libfaad/*.c).FullName
Invoke-Expression (Get-Content work/aac.ps1)[1]
$bfiles=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName
& $z cc @flags "-I$pwd/work/title5" "-I$pwd/work/faad/include" "-I$pwd/work/faad/libfaad" "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" -DBR_USE_WIN32_RAND=0 -DBR_USE_WIN32_TIME=0 -DBR_RDRAND=0 -DBR_SSE2=0 work/title5/mock.c $files $bfiles -lws2_32 -lbcrypt -o work/mock.exe 2>work/mock.log
if($?){./work/mock.exe}else{Get-Content work/mock.log -First 14}


