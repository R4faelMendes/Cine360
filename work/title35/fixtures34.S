.section .rodata
.balign 128
.global clip1080,end1080,clip720,end720,clipWide,endWide,clipAV,endAV
clip1080:
.incbin "../bench35/test1080.ts"
end1080:
.balign 128
clip720:
.incbin "../bench35/test720.ts"
end720:
.balign 128
clipWide:
.incbin "../bench35/testWide.ts"
endWide:
.balign 128
clipAV:
.incbin "../bench35/av.ts"
endAV:
