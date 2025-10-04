#include <stdio.h>
#include <stdbool.h>

#include "../../kernel/arch/i386/gdt.h"
#include "../../kernel/arch/i386/pit.h"
#include "../../kernel/arch/i386/pic.h"
#include "../../kernel/arch/i386/irq.h"
#include "../../kernel/arch/i386/idt.h"
#include <kernel/tty.h>

void kernel_main(void) {
	terminal_initialize();

    gdt_install();
    idt_install();
    pic_remap(0x20, 0x28);

	printf("Hello, kernel World!\n");

    pit_init(100);
    register_irq_handler(0, pit_tick_handler);

    asm volatile("sti");
	// printf("Hello, kernel World!\n");
    //
    while (true) {}
}
