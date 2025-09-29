#include "pic.h"
#include "pit.h"
#include <stdint.h>

typedef void (*irq_handler_t)(void);
static irq_handler_t irq_handlers[16] = {0};

/* register a handler for IRQ n (0..15) */
void register_irq_handler(uint8_t irq, irq_handler_t handler) {
    irq_handlers[irq] = handler;
}

/* generic dispatcher called from stubs */
void irq_handler(uint8_t irq) {
    if (irq < 16 && irq_handlers[irq])
        irq_handlers[irq]();
    pic_send_eoi(irq);
}
