$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title31/test_video28.c -o work/test_video31.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video31.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title31/controls30.c -o work/controls31.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls31.exe
if($LASTEXITCODE){throw 'controls test'}
