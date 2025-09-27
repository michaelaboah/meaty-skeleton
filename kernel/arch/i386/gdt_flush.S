/* gdt.S -- load GDTR and reload segments */

.globl gdt_flush
.extern gp       /* gp is defined in C as the GDTPtr */

gdt_flush:
    lgdt gp          /* load the GDTR from gp */

    /* reload data segment registers with selector 0x10 (kernel data) */
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss

    /* far jump to reload CS with selector 0x08 (kernel code) */
    ljmp $0x08, $flush_cs

flush_cs:
    ret

