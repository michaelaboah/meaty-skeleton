#ifndef IDT_H
#define IDT_H

#include <stdint.h>

#define IDT_ENTRIES 256

/* 32-bit IDT entry (protected mode) */
struct IDTEntry {
    uint16_t base_low;
    uint16_t sel;
    uint8_t  always0;
    uint8_t  flags; /* type + DPL + P */
    uint16_t base_high;
} __attribute__((packed));

struct IDTPtr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

extern void idt_load(struct IDTPtr *ptr); /* assembly wrapper */
extern void idt_install(void);

#endif
