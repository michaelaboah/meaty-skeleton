#include <stdio.h>

#include "../../kernel/arch/i386/gdt.h"
#include <kernel/tty.h>

void kernel_main(void) {
    // gdt_install();
	terminal_initialize();
	printf("Hello, kernel World!\n");
	printf("Hello, kernel World!\n");
}
