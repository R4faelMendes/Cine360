$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title30/test_video28.c -o work/test_video30.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video30.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title30/controls30.c -o work/controls30.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls30.exe
if($LASTEXITCODE){throw 'controls test'}
