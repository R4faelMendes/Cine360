$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title34/test_video28.c -o work/test_video34.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video34.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title34/controls30.c -o work/controls34.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls34.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title34/test_filter32.c -o work/filter34.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter34.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title34/test_library33.c -o work/library34.exe
if($LASTEXITCODE){throw 'library build'}
./work/library34.exe
if($LASTEXITCODE){throw 'library test'}
