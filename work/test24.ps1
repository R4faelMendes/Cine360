param([string]$v)
$s=Get-Content "work/title$v/hls.h" -Raw
$s.Substring($s.IndexOf('static char *line6'),$s.IndexOf('static int play_url6')-$s.IndexOf('static char *line6')).Replace('#include "tube8.h"','')|Set-Content work/title24/engine21.inc
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -Wall -Wextra work/title24/test24.c -o work/test24.exe
if($?){./work/test24.exe}



