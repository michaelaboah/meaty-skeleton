#include <stdio.h>
#include <stdbool.h>

#include "../../kernel/arch/i386/gdt.h"
#include "../../kernel/arch/i386/pit.h"
#include "../../kernel/arch/i386/pic.h"
#include "../../kernel/arch/i386/irq.h"
#include "../../kernel/arch/i386/idt.h"
#include <kernel/tty.h>

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

void kernel_main(void) {
	terminal_initialize();

    gdt_install();
    idt_install();
    pic_remap(0x20, 0x28);
    outb(0x21, inb(0x21) & ~1);
    // pic_unmask_irq0();
    register_irq_handler(0, pit_tick_handler);
    pit_init(100);
    asm volatile("sti");

	printf("Hello, kernel World!\n");


	// printf("Hello, kernel World!\n");
    //
    while (true) {}
}
