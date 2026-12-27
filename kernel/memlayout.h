// Physical memory layout

// qemu -machine virt is set up like this,
// based on qemu's hw/riscv/virt.c:
//
// 00001000 -- boot ROM, provided by qemu
// 02000000 -- CLINT
// 0C000000 -- PLIC
// 10000000 -- uart0
// 10001000 -- virtio disk
// 80000000 -- qemu's boot ROM loads the kernel here,
//             then jumps here.
// unused RAM after 80000000.

// the kernel uses physical memory thus:
// 80000000 -- entry.S, then kernel text and data
// end -- start of kernel page allocation area
// PHYSTOP -- end RAM used by the kernel

#ifdef D1
// Allwinner D1 (T-Head C906), started by allwinner_d1_hal ("xv6" command):
// 02500000 -- uart0 (16550-like, registers 4 bytes apart)
// 10000000 -- PLIC
// 14000000 -- CLINT (also has an S-mode timer compare register)
// 40000000 -- DRAM: allwinner_d1_hal below 0x50000000
// 50000000 -- xv6 kernel, copied here by the HAL, then jumped to
#define UART0          0x02500000L
#define UART0_IRQ      18
#define UART_REG_SHIFT 2

#define CLINT_BASE      0x14000000L
// S-mode timer compare CLINT_STIMECMPL/H: riscv.h (w_stimecmp)

#define PLIC                 0x10000000L
#define PLIC_CTRL            (PLIC + 0x1FFFFC)  // C906: bit 0 = S-mode may program the PLIC
#else
// qemu puts UART registers here in physical memory.
#define UART0     0x10000000L
#define UART0_IRQ 10
#define UART_REG_SHIFT 0

// virtio mmio interface
#define VIRTIO0     0x10001000
#define VIRTIO0_IRQ 1

// core-local interrupt controller (CLINT)
#define CLINT_BASE  0x02000000L
#define CLINT(hart) (CLINT_BASE + (hart) * 4)

// qemu puts platform-level interrupt controller (PLIC) here.
#define PLIC                 0x0c000000L
#endif
#define PLIC_PRIORITY        (PLIC + 0x0)
#define PLIC_PENDING         (PLIC + 0x1000)
#define PLIC_SENABLE(hart)   (PLIC + 0x2080 + (hart) * 0x100)
#define PLIC_SPRIORITY(hart) (PLIC + 0x201000 + (hart) * 0x2000)
#define PLIC_SCLAIM(hart)    (PLIC + 0x201004 + (hart) * 0x2000)

// the kernel expects there to be RAM
// for use by the kernel and user pages
// from physical address 0x80000000 to PHYSTOP.
#ifdef D1
#define KERNBASE 0x50000000L
#else
#define KERNBASE 0x80000000L
#endif
#define PHYSTOP  (KERNBASE + 128 * 1024 * 1024)

// map the trampoline page to the highest address,
// in both user and kernel space.
#define TRAMPOLINE (MAXVA - PGSIZE)

// map kernel stacks beneath the trampoline,
// each surrounded by invalid guard pages.
#define KSTACK(p) (TRAMPOLINE - ((p) + 1) * 2 * PGSIZE)

// User memory layout.
// Address zero first:
//   text
//   original data and bss
//   fixed-size stack
//   expandable heap
//   ...
//   TRAPFRAME (p->trapframe, used by the trampoline)
//   TRAMPOLINE (the same page as in the kernel)
#define TRAPFRAME (TRAMPOLINE - PGSIZE)
