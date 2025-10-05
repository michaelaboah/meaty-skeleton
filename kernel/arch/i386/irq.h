#ifndef IRQ_H
#define IRQ_H

#include <stdint.h>


typedef void (*irq_handler_t)(void);

void register_irq_handler(uint8_t irq, irq_handler_t handler);
void irq_handler(uint8_t irq);

#endif
