# File system image for the RAM disk (ramdisk.c), PLATFORM=d1.
# In .data: the RAM disk is writable.
        .section .data
        .balign 4096
        .globl fsimg
fsimg:
        .incbin "fs.img"
        .globl fsimg_end
fsimg_end:
