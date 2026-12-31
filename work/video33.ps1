$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title33/test_video28.c -o work/test_video33.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video33.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title33/controls30.c -o work/controls33.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls33.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title33/test_filter32.c -o work/filter33.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter33.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title33/test_library33.c -o work/library33.exe
if($LASTEXITCODE){throw 'library build'}
./work/library33.exe
if($LASTEXITCODE){throw 'library test'}
