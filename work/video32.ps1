$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title32/test_video28.c -o work/test_video32.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video32.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title32/controls30.c -o work/controls32.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls32.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title32/test_filter32.c -o work/filter32.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter32.exe
if($LASTEXITCODE){throw 'filter checks'}
