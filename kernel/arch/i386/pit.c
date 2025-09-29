#include "pit.h"
#include "stdio.h"
#include "pic.h"


static volatile uint64_t ticks = 0;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void pit_init(uint32_t frequency) {
    uint32_t divisor = 1193180 / frequency;

    /* channel 0, lobyte/hibyte, mode 2 (rate generator) */
    outb(0x43, 0x36);               /* control port */
    outb(0x40, divisor & 0xFF);     /* low byte */
    outb(0x40, (divisor >> 8) & 0xFF); /* high byte */

    /* Enable IRQ0 in PIC if masked */
    /* assume PIC remap already done */
}

uint64_t pit_get_ticks(void) {
    return ticks;
}

void pit_tick_handler(void) {
    ticks++;

    if (ticks % 100 == 0) {
        printf("ticks: %llu\n", ticks);
    }

    pic_send_eoi(0); // IRQ0 EOI
}
