.section .rodata
.balign 128
.global clip1080,end1080,clip720,end720,clipWide,endWide,clipAV,endAV,clipCrop,endCrop
clip1080:
.incbin "../bench38/test1080.ts"
end1080:
.balign 128
clip720:
.incbin "../bench38/test720.ts"
end720:
.balign 128
clipWide:
.incbin "../bench38/testWide.ts"
endWide:
.balign 128
clipCrop:
.incbin "../bench38/testCrop.ts"
endCrop:
.balign 128
clipAV:
.incbin "../bench38/av.ts"
endAV:
