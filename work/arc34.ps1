$ErrorActionPreference='Stop'
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
if(!(Test-Path work/ff34)){
 New-Item work/ff34 -ItemType Directory|Out-Null
 foreach($dir in 'libavcodec','libavutil','compat'){
  Copy-Item "work/ffmpeg-7.1.5/$dir" work/ff34 -Recurse
 }
}
Copy-Item work/ffmpeg-7.1.5/config.h,work/ffmpeg-7.1.5/config_components.h,work/ffmpeg-7.1.5/list9.txt work/ff34
Push-Location work/ff34
try{
 $s=(Get-Content config.h -Raw).Replace('HAVE_PTHREADS 0','HAVE_PTHREADS 1').Replace('HAVE_THREADS 0','HAVE_THREADS 1').Replace('HAVE_THREADS_DISABLED 1','HAVE_THREADS_DISABLED 0')
 $s | Set-Content config.h -Encoding ascii
 $files=@(Get-Content list9.txt)+@('libavcodec/pthread.c','libavcodec/pthread_slice.c','libavcodec/pthread_frame.c','libavutil/slicethread.c')
 & $z build-lib -target powerpc-linux-musl -O ReleaseFast -lc '-femit-bin=../ff34.a' -I. -cflags -std=gnu11 -fno-stack-protector -DNDEBUG -DHAVE_AV_CONFIG_H -DBUILDING_avcodec -D_ISOC99_SOURCE -D_FILE_OFFSET_BITS=64 -ffunction-sections -fdata-sections -fno-builtin -O3 -w -- @files 2>../ff34.log
 if($LASTEXITCODE){throw 'FFmpeg build failed'}
}finally{Pop-Location;Get-Content work/ff34.log -First 8}
