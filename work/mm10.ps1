$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$files=(Get-ChildItem work/title10/avc/*.c).FullName+(Get-ChildItem work/faad/libfaad/*.c).FullName
Invoke-Expression (Get-Content work/aac.ps1)[1]
$bfiles=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName
$fffiles=Get-Content work/ffmpeg-7.1.5/list9.txt | ForEach-Object {"work/ffmpeg-7.1.5/$_"}
$fffiles | Set-Content work/fffiles.rsp -Encoding ascii
& $z cc @flags -w "-I$pwd/work/title10" "-I$pwd/work/faad/include" "-I$pwd/work/faad/libfaad" "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" -DBR_USE_WIN32_RAND=0 -DBR_USE_WIN32_TIME=0 -DBR_RDRAND=0 -DBR_SSE2=0 "-I$pwd/work/ffmpeg-7.1.5" work/title10/ffbridge.c work/title10/mock.c work/pc9.a work/title10/duk/duktape.c $files $bfiles -lws2_32 -lbcrypt -o work/mock10.exe 2>work/mock10.log
if($?){./work/mock10.exe}else{Get-Content work/mock10.log -First 14}








