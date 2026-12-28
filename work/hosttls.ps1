$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$files=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName
& $z cc -std=gnu11 -O2 -DBR_USE_WIN32_RAND=0 -DBR_USE_WIN32_TIME=0 -DBR_RDRAND=0 -DBR_SSE2=0 "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" work/hosttls.c $files -lws2_32 -lbcrypt -o work/hosttls.exe 2>work/hosttls.log
if($?){./work/hosttls.exe}else{Get-Content work/hosttls.log -First 8}

