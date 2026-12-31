.section .rodata
.balign 128
.global clip1080,end1080,clip720,end720,clipWide,endWide,clipAV,endAV
clip1080:
.incbin "../bench34/test1080.ts"
end1080:
.balign 128
clip720:
.incbin "../bench34/test720.ts"
end720:
.balign 128
clipWide:
.incbin "../bench34/testWide.ts"
endWide:
.balign 128
clipAV:
.incbin "../bench34/av.ts"
endAV:
