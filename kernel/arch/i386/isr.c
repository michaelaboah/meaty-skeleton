#include <stdint.h>
#include <stdio.h>
#include <kernel/tty.h> /* optional */
#include "pic.h" /* optional */
#include "irq.h"  // For irq_handler

typedef struct regs {
    uint32_t gs, fs, es, ds;     // Saved segments (add these)
    uint32_t edi, esi, ebp, dummy_esp, ebx, edx, ecx, eax;  // pushal (esp ignored)
    uint32_t int_no, err_code;   // From stubs
    uint32_t eip, cs, eflags, useresp, ss;  // CPU-pushed frame
} regs_t;

void isr_common_handler(regs_t *r, uint32_t vector, uint32_t errcode) {
    static uint32_t debug_tick = 0;  // Counter for throttling

    /* Route IRQs to your dispatcher */
    if (vector >= 32 && vector <= 47) {
        uint8_t irq = vector - 32;
        
        // Throttled debug: Print vec/err every 10th IRQ only
        if (++debug_tick % 10 == 0) {
            printf("IRQ%u: vec=%u err=%u\n", irq, (unsigned)vector, (unsigned)errcode);
        }
        
        irq_handler(irq);  // Runs pit_tick_handler for IRQ0
        pic_send_eoi(irq); // EOI last, after handler (safe since cli in stub)
        return;
    }

    /* Exceptions: Always print and halt */
    if (vector < 32) {
        printf("EXCEPTION %u (err=0x%x) at EIP=0x%x — halting\n", 
               (unsigned)vector, (unsigned)errcode, r->eip);  // Use full regs now
        for (;;);
    }
}
