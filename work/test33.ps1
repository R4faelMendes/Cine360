param([string]$v)
$s=Get-Content "work/title$v/hls.h" -Raw
$s.Substring($s.IndexOf('static char *line6'),$s.IndexOf('static int play_url6')-$s.IndexOf('static char *line6')).Replace('#include "tube8.h"','').Replace('#include "nest25.h"','')|Set-Content work/title33/engine21.inc
$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -Wall -Wextra work/title33/test27.c -o work/test33.exe
if($?){./work/test33.exe}
