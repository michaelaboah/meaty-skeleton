.section .text
.code32
.globl isr_stub_table
.extern isr_common_asm      /* From isr_common.S */

/* =============================================================
   MACROS
   ============================================================= */

/* For exceptions that do NOT push an error code */
.macro ISR_NOERR num
    .globl isr\num
isr\num:
    cli
    pushl $\num             /* vector number */
    pushl $0                /* dummy error code */
    pushal
    call isr_common_asm
    addl $8, %esp           /* pop vector + errcode */
    sti
    iret
.endm

/* For exceptions that DO push an error code (8, 10–14, 17) */
.macro ISR_ERR num
    .globl isr\num
isr\num:
    cli
    pushl $\num             /* vector number (CPU already pushed errcode) */
    pushal
    call isr_common_asm
    addl $4, %esp           /* pop vector only */
    sti
    iret
.endm

/* IRQ handler macro */
.macro IRQ_STUB irqnum vector
    .globl irq\irqnum
irq\irqnum:
    cli
    pushl $\vector          /* vector number */
    pushl $0                /* dummy error code */
    pushal
    call isr_common_asm
    addl $8, %esp           /* pop vector + errcode */
    sti
    iret
.endm


/* =============================================================
   EXCEPTIONS (CPU-defined)
   ============================================================= */

/* Exceptions without error code */
ISR_NOERR 0
ISR_NOERR 1
ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7
ISR_ERR   8
ISR_NOERR 9
ISR_ERR   10
ISR_ERR   11
ISR_ERR   12
ISR_ERR   13
ISR_ERR   14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR   17
ISR_NOERR 18
ISR_NOERR 19
ISR_NOERR 20
ISR_NOERR 21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_NOERR 29
ISR_NOERR 30
ISR_NOERR 31


/* =============================================================
   HARDWARE IRQs (remapped 32–47)
   ============================================================= */
IRQ_STUB 0, 32
IRQ_STUB 1, 33
IRQ_STUB 2, 34
IRQ_STUB 3, 35
IRQ_STUB 4, 36
IRQ_STUB 5, 37
IRQ_STUB 6, 38
IRQ_STUB 7, 39
IRQ_STUB 8, 40
IRQ_STUB 9, 41
IRQ_STUB 10, 42
IRQ_STUB 11, 43
IRQ_STUB 12, 44
IRQ_STUB 13, 45
IRQ_STUB 14, 46
IRQ_STUB 15, 47


/* =============================================================
   FORCE LINK
   ============================================================= */
.set isr_stub_table, isr0

