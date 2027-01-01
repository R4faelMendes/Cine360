$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title39/test_video28.c -o work/test_video39.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video39.exe
if($LASTEXITCODE){throw 'video test'}

& $z cc -O2 -UNDEBUG -Wall -Wextra work/title39/controls30.c -o work/controls39.exe
if($LASTEXITCODE){throw 'controls build'}
./work/controls39.exe
if($LASTEXITCODE){throw 'controls test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Wno-unused-variable work/title39/test_filter32.c -o work/filter39.exe
if($LASTEXITCODE){throw 'filter build'}
./work/filter39.exe
if($LASTEXITCODE){throw 'filter checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title39/test_library33.c -o work/library39.exe
if($LASTEXITCODE){throw 'library build'}
./work/library39.exe
if($LASTEXITCODE){throw 'library test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title39/test_playback35.c -o work/playback39.exe
if($LASTEXITCODE){throw 'playback build'}
./work/playback39.exe
if($LASTEXITCODE){throw 'playback test'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable work/title39/test_ahead36.c -o work/ahead39.exe
if($LASTEXITCODE){throw 'ahead build'}
./work/ahead39.exe
if($LASTEXITCODE){throw 'ahead checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title39/test_history37.c -o work/history39.exe
if($LASTEXITCODE){throw 'history build'}
./work/history39.exe
if($LASTEXITCODE){throw 'history checks'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror -Wno-unused-function work/title39/test_br38.c -o work/br39.exe
if($LASTEXITCODE){throw 'Portuguese test build'}
./work/br39.exe
if($LASTEXITCODE){throw 'Portuguese tests'}
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title39/test_range39.c -o work/range39.exe
if($LASTEXITCODE){throw 'MP4 range build'}
./work/range39.exe
if($LASTEXITCODE){throw 'MP4 range checks'}
