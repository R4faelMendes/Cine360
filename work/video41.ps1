$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title41/test_video28.c -o work/test_video41.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video41.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title41/controls30.c -o work/controls41.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls41.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title41/test_filter32.c -o work/filter41.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter41.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title41/test_library33.c -o work/library41.exe
if($LASTEXITCODE){throw 'library build'}
./work/library41.exe
if($LASTEXITCODE){throw 'library test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title41/test_playback35.c -o work/playback41.exe
if($LASTEXITCODE){throw 'playback build'}
./work/playback41.exe
if($LASTEXITCODE){throw 'playback test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable work/title41/test_ahead36.c -o work/ahead41.exe
if($LASTEXITCODE){throw 'ahead build'}
./work/ahead41.exe
if($LASTEXITCODE){throw 'ahead checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title41/test_history37.c -o work/history41.exe
if($LASTEXITCODE){throw 'history build'}
./work/history41.exe
if($LASTEXITCODE){throw 'history checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function work/title41/test_br38.c -o work/br41.exe
if($LASTEXITCODE){throw 'Portuguese test build'}
./work/br41.exe
if($LASTEXITCODE){throw 'Portuguese tests'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title41/test_range39.c -o work/range41.exe
if($LASTEXITCODE){throw 'MP4 range build'}
./work/range41.exe
if($LASTEXITCODE){throw 'MP4 range checks'}

& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title41/test_menu40.c -o work/menu41.exe
if($LASTEXITCODE){throw 'menu build'}
./work/menu41.exe
if($LASTEXITCODE){throw 'menu checks'}
