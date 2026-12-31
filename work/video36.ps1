$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title36/test_video28.c -o work/test_video36.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video36.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title36/controls30.c -o work/controls36.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls36.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title36/test_filter32.c -o work/filter36.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter36.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title36/test_library33.c -o work/library36.exe
if($LASTEXITCODE){throw 'library build'}
./work/library36.exe
if($LASTEXITCODE){throw 'library test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title36/test_playback35.c -o work/playback36.exe
if($LASTEXITCODE){throw 'playback build'}
./work/playback36.exe
if($LASTEXITCODE){throw 'playback test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable work/title36/test_ahead36.c -o work/ahead36.exe
if($LASTEXITCODE){throw 'ahead build'}
./work/ahead36.exe
if($LASTEXITCODE){throw 'ahead checks'}
