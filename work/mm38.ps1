$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$files=(Get-ChildItem work/title38/avc/*.c).FullName+(Get-ChildItem work/faad/libfaad/*.c).FullName
Invoke-Expression (Get-Content work/aac.ps1)[1]
$bfiles=(Get-ChildItem work/bearssl-0.6/src -Recurse -Filter *.c).FullName
$fffiles=Get-Content work/ffmpeg-7.1.5/list9.txt | ForEach-Object {"work/ffmpeg-7.1.5/$_"}
$fffiles | Set-Content work/fffiles.rsp -Encoding ascii
& $z cc @flags -w "-I$pwd/work/title38" "-I$pwd/work/faad/include" "-I$pwd/work/faad/libfaad" "-I$pwd/work/bearssl-0.6/inc" "-I$pwd/work/bearssl-0.6/src" -DBR_USE_WIN32_RAND=0 -DBR_USE_WIN32_TIME=0 -DBR_RDRAND=0 -DBR_SSE2=0 "-I$pwd/work/ffmpeg-7.1.5" work/title38/ffbridge.c work/title38/q.c work/classicpc11.a work/title38/mock.c work/pc9.a work/title38/duk/duktape.c $files $bfiles -lws2_32 -lbcrypt -o work/mock38.exe 2>work/mock32.log
if($?){./work/mock38.exe}else{Get-Content work/mock32.log -First 14}
