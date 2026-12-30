$z=(Get-ChildItem work/node_modules -Filter zig.exe -Recurse).FullName
& $z cc -O2 -UNDEBUG -Wall -Wextra -Werror work/title29/test_video28.c -o work/test_video28.exe
if($LASTEXITCODE){throw 'video test build'}
& ./work/test_video28.exe
if($LASTEXITCODE){throw 'video test'}
