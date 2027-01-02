$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
$ff=if(Test-Path work/package/ffmpeg.exe){'./work/package/ffmpeg.exe'}else{'ffmpeg'}
& $ff -loglevel error -y -f lavfi -i testsrc2=size=1920x1080:rate=24 -frames:v 12 -c:v libx264 -pix_fmt yuv420p -f h264 work/full30.264
if($LASTEXITCODE){throw 'fixture'}
& $z cc -O2 -Wall -Wextra "-I$pwd/work/ffmpeg-7.1.5" work/title42/testHD30.c work/title42/ffbridge.c work/pc9.a -lbcrypt -o work/hd42.exe
if($LASTEXITCODE){throw 'compiler'}
./work/hd42.exe
if($LASTEXITCODE){throw 'decode'}
