#include "gdt.h"

/* GDT layout:
 * 0: null
 * 1: kernel code (selector 0x08)
 * 2: kernel data (selector 0x10)
 * 3: user code   (selector 0x18)
 * 4: user data   (selector 0x20)
 * 5: long-mode code placeholder (selector 0x28)
 */

static struct GDTEntry gdt[6];
static struct GDTEntry ldt[6];
struct GDTPtr gp;

// extern void gdt_flush(void); /* implemented in gdt.s */

static void gdt_set_entry(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt[num].base_low    = (base & 0xFFFF);
    gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt[num].base_high   = (base >> 24) & 0xFF;

    gdt[num].limit_low   = (limit & 0xFFFF);
    gdt[num].granularity = ( (limit >> 16) & 0x0F );

    gdt[num].granularity |= (gran & 0xF0);
    gdt[num].access      = access;
}

void gdt_install(void) {
    /* Null descriptor */
    gdt_set_entry(0, 0, 0, 0, 0);

    /* Kernel code: base=0, limit=0xFFFFF, access=0x9A, gran=0xCF */
    /* 0x9A = present, ring0, code/executable, readable */
    /* 0xCF = G=1 4K gran, D/B=1 (32-bit), limit high nibble = 0xF */
    gdt_set_entry(1, 0x00000000, 0x000FFFFF, 0x9A, 0xCF);

    /* Kernel data: access=0x92 (present, ring0, data RW) */
    gdt_set_entry(2, 0x00000000, 0x000FFFFF, 0x92, 0xCF);

    /* User code (ring3): access=0xFA (present, ring3, code/read) */
    gdt_set_entry(3, 0x00000000, 0x000FFFFF, 0xFA, 0xCF);

    /* User data (ring3): access=0xF2 (present, ring3, data RW) */
    gdt_set_entry(4, 0x00000000, 0x000FFFFF, 0xF2, 0xCF);

    /* 64-bit code descriptor placeholder:
     * access = 0x9A (code segment), gran = 0xA0 (G=1, L=1, D/B=0)
     * limit set to 0 (ignored in long mode), granularity's low nibble 0.
     */
    gdt_set_entry(5, 0x0, 0x0, 0x9A, 0xA0);

    // LDT
    gdt_set_entry(6, (uint32_t)&ldt, sizeof(ldt)-1, 0x82, 0xCF);

    /* Fill GDTR */
    gp.limit = sizeof(gdt) - 1;
    gp.base  = (uint32_t)&gdt;

    /* Flush/load GDT and reload segment registers */
    gdt_flush();
}

