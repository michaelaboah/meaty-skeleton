#ifndef PIC_H
#define PIC_H

#include <stdint.h>

extern void pic_remap(int offset1, int offset2);
void pic_send_eoi(unsigned char irq);
void pic_unmask_irq0(void);

#endif
