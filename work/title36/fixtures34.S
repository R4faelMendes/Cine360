.section .rodata
.balign 128
.global clip1080,end1080,clip720,end720,clipWide,endWide,clipAV,endAV,clipCrop,endCrop
clip1080:
.incbin "../bench36/test1080.ts"
end1080:
.balign 128
clip720:
.incbin "../bench36/test720.ts"
end720:
.balign 128
clipWide:
.incbin "../bench36/testWide.ts"
endWide:
.balign 128
clipCrop:
.incbin "../bench36/testCrop.ts"
endCrop:
.balign 128
clipAV:
.incbin "../bench36/av.ts"
endAV:
