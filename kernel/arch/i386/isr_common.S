.section .text
.code32
.globl isr_common_asm
.extern isr_common_handler

isr_common_asm:
    pushl %eax
    pushl %ecx
    pushl %edx

    leal 4(%esp), %eax          # regs_ptr
    movl 40(%esp), %edx         # errcode
    movl 36(%esp), %ecx         # vector

    pushl %edx                  # errcode
    pushl %ecx                  # vector
    pushl %eax                  # regs
    call isr_common_handler
    addl $12, %esp

    popl %edx
    popl %ecx
    popl %eax
    ret

