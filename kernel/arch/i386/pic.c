#include <stdint.h>
#include "pic.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

/* Remap PIC: master -> 0x20..0x27, slave -> 0x28..0x2F */
void pic_remap(int offset1, int offset2) {
    uint8_t a1 = inb(PIC1_DATA);
    uint8_t a2 = inb(PIC2_DATA);

    outb(PIC1_COMMAND, 0x11); /* start init */
    outb(PIC2_COMMAND, 0x11);
    outb(PIC1_DATA, offset1); /* master offset */
    outb(PIC2_DATA, offset2); /* slave offset */
    outb(PIC1_DATA, 0x04);    /* tell master about slave at IRQ2 */
    outb(PIC2_DATA, 0x02);    /* tell slave its cascade identity */
    outb(PIC1_DATA, 0x01);    /* 8086 mode */
    outb(PIC2_DATA, 0x01);

    outb(PIC1_DATA, a1); /* restore saved masks */
    outb(PIC2_DATA, a2);
}

void pic_send_eoi(unsigned char irq) {
    if (irq >= 8) {
        outb(PIC2_COMMAND, 0x20);
    }
    outb(PIC1_COMMAND, 0x20);
}

void pic_unmask_irq0(void) {
    outb(PIC1_DATA, inb(PIC1_DATA) & ~0x01);  // Clear bit 0
}
