$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title35/test_video28.c -o work/test_video35.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video35.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title35/controls30.c -o work/controls35.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls35.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title35/test_filter32.c -o work/filter35.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter35.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title35/test_library33.c -o work/library35.exe
if($LASTEXITCODE){throw 'library build'}
./work/library35.exe
if($LASTEXITCODE){throw 'library test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title35/test_playback35.c -o work/playback35.exe
if($LASTEXITCODE){throw 'playback build'}
./work/playback35.exe
if($LASTEXITCODE){throw 'playback test'}
