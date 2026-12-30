$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$bfiles=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName
& $z cc -O2 -DNDEBUG "-I$pwd/work/title25" "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" -DBR_USE_WIN32_RAND=0 -DBR_USE_WIN32_TIME=0 -DBR_RDRAND=0 -DBR_SSE2=0 work/title25/https17.c $bfiles -lws2_32 -lbcrypt -o work/upbolt25.exe 2>work/upbolt25.log
if($?){./work/upbolt25.exe 'https://megafrixapi.com/desktop/1.2.2/?page=viewItem&id=66628422'}else{Get-Content work/upbolt25.log -First 6}










