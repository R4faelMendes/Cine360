$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$bfiles=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName
& $z cc -O2 -DNDEBUG "-I$pwd/work/title16" "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" -DBR_USE_WIN32_RAND=0 -DBR_USE_WIN32_TIME=0 -DBR_RDRAND=0 -DBR_SSE2=0 work/title16/https16.c $bfiles -lws2_32 -lbcrypt -o work/https16.exe 2>work/https16.log
if($?){./work/https16.exe}else{Get-Content work/https16.log -First 6}
