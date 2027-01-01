.section .rodata
.balign 128
.global clip1080,end1080,clip720,end720,clipWide,endWide,clipAV,endAV,clipCrop,endCrop
clip1080:
.incbin "../bench39/test1080.ts"
end1080:
.balign 128
clip720:
.incbin "../bench39/test720.ts"
end720:
.balign 128
clipWide:
.incbin "../bench39/testWide.ts"
endWide:
.balign 128
clipCrop:
.incbin "../bench39/testCrop.ts"
endCrop:
.balign 128
clipAV:
.incbin "../bench39/av.ts"
endAV:
.balign 128
.global mp4Start39,mp4End39
mp4Start39:
.incbin "../bench39/diagnostic.mp4"
mp4End39:
