//
// RAM disk for boards without virtio (PLATFORM=d1): the file system image
// fs.img is built into the kernel (fsimg.S, writable data); a disk block
// is a memmove. Provides the virtio_disk_* functions bio.c and main.c use.
// Changes are lost at reset.
//

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"
#include "buf.h"
#include "defs.h"

extern uchar fsimg[], fsimg_end[];  // fsimg.S

void
virtio_disk_init(void)
{
  if (fsimg_end - fsimg < FSSIZE * BSIZE)
    panic("ramdisk: fs.img smaller than FSSIZE");
}

// read (write == 0) or write one block; done before return
void
virtio_disk_rw(struct buf *b, int write)
{
  uchar *block = fsimg + (uint64)b->blockno * BSIZE;

  if (b->blockno >= FSSIZE)
    panic("ramdisk: block out of range");
  if (write)
    memmove(block, b->data, BSIZE);
  else
    memmove(b->data, block, BSIZE);
}

// no interrupts: every request is finished in virtio_disk_rw
void
virtio_disk_intr(void)
{
}
