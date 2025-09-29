#include <stdint.h>
#include <stdio.h>
#include <kernel/tty.h> /* optional */
#include "pic.h" /* optional */

typedef struct regs {
    uint32_t eax, ecx, edx, ebx, esp, ebp, esi, edi;
    /* after pushal comes vector and errcode on the original stack; we get them as params */
} regs_t;

/* keep prototype that isr_common.S expects */
void isr_common_handler(regs_t *r, uint32_t vector, uint32_t errcode) {
    /* simple debug print */
    printf("interrupt: vec=%u err=%u\n", (unsigned)vector, (unsigned)errcode);

    /* handle IRQs 32..47 -> send EOI for PIC if you hooked PIC */
    if (vector >= 32 && vector <= 47) {
        /* Example for master PIC (IRQ0..7) and slave PIC (IRQ8..15)
           send to PICs. Implement pic_eoi() in your PIC driver. */
        // extern void pic_send_eoi(unsigned irq);
        pic_send_eoi(vector - 32);
    }

    /* For exceptions you may want to halt or dump registers */
    if (vector < 32) {
        printf("exception %u occurred — halting\n", (unsigned)vector);
        for (;;); /* halt for now (replace with better recovery) */
    }
}

