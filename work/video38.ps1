$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title38/test_video28.c -o work/test_video38.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video38.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title38/controls30.c -o work/controls38.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls38.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title38/test_filter32.c -o work/filter38.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter38.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title38/test_library33.c -o work/library38.exe
if($LASTEXITCODE){throw 'library build'}
./work/library38.exe
if($LASTEXITCODE){throw 'library test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title38/test_playback35.c -o work/playback38.exe
if($LASTEXITCODE){throw 'playback build'}
./work/playback38.exe
if($LASTEXITCODE){throw 'playback test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable work/title38/test_ahead36.c -o work/ahead38.exe
if($LASTEXITCODE){throw 'ahead build'}
./work/ahead38.exe
if($LASTEXITCODE){throw 'ahead checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title38/test_history37.c -o work/history38.exe
if($LASTEXITCODE){throw 'history build'}
./work/history38.exe
if($LASTEXITCODE){throw 'history checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function work/title38/test_br38.c -o work/br38.exe
if($LASTEXITCODE){throw 'Portuguese test build'}
./work/br38.exe
if($LASTEXITCODE){throw 'Portuguese tests'}
