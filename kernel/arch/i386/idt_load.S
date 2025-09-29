    .text
    .code32
    .globl idt_load
    .type idt_load, @function
idt_load:
    pushl %ebp
    movl %esp, %ebp
    movl 8(%ebp), %eax   /* pointer to IDTPtr */
    lidt (%eax)
    movl %ebp, %esp
    popl %ebp
    ret
