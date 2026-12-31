const fs=require('fs'),assert=require('assert'),parse=eval(JSON.parse(fs.readFileSync(__dirname+'/resolve.inc','utf8')));
for(const [input,out] of [
['<source data-src="/film.mp4?a=1&amp;b=2">','/film.mp4?a=1&b=2'],
['<video data-hls="https://example.org/test.m3u8">','https://example.org/test.m3u8'],
['window.playerConfig = {"data":{"streams":[{"hlsUrl":"/one.m3u8"}]}};','/one.m3u8'],
['{"video":{"playbackUrl":"https://example.org/t.mp4"}}','https://example.org/t.mp4'],
['{"file":"http://example.org/file.mp4"}',''],
['{"drm":true,"file":"/d.mp4"}',''],
['<title>Title.mp4</title>','']])assert.strictEqual(parse(input),out);
console.log('7/7');
for(let file of process.argv.slice(2)) console.log(file,parse(fs.readFileSync(file,'utf8'))?'link':'sem link');
