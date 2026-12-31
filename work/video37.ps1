$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title37/test_video28.c -o work/test_video37.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video37.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title37/controls30.c -o work/controls37.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls37.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title37/test_filter32.c -o work/filter37.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter37.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title37/test_library33.c -o work/library37.exe
if($LASTEXITCODE){throw 'library build'}
./work/library37.exe
if($LASTEXITCODE){throw 'library test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title37/test_playback35.c -o work/playback37.exe
if($LASTEXITCODE){throw 'playback build'}
./work/playback37.exe
if($LASTEXITCODE){throw 'playback test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable work/title37/test_ahead36.c -o work/ahead37.exe
if($LASTEXITCODE){throw 'ahead build'}
./work/ahead37.exe
if($LASTEXITCODE){throw 'ahead checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title37/test_history37.c -o work/history37.exe
if($LASTEXITCODE){throw 'history build'}
./work/history37.exe
if($LASTEXITCODE){throw 'history checks'}
