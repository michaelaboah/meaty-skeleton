    .section .text
    .code32
    .globl isr_common_asm
    .extern isr_common_handler   /* C: void isr_common_handler(struct regs *r, uint32_t vec, uint32_t err); */

    /*
     Stack at isr_common_asm entry (after call was made by stub):
     esp -> return_addr
            <saved regs block (pushal) = 8 regs = 32 bytes>
            vector (pushl)
            errcode (pushl)
     We will compute:
       regs_ptr = esp + 4    (skip return addr)
       vector   = [esp + 4 + 32] = esp + 36
       errcode  = [esp + 4 + 36] = esp + 40
     */

isr_common_asm:
    /* save caller-saved regs we will clobber (ecx,eax,edx used) */
    pushl %eax
    pushl %ecx
    pushl %edx

    /* regs_ptr = esp + 4 (skip return addr) */
    leal 4(%esp), %eax

    /* load vector and errcode into registers for pushing */
    movl 36(%esp), %edx    /* vector */
    movl 40(%esp), %ecx    /* errcode */

    /* push args in right-to-left order for cdecl: errcode, vector, regs_ptr */
    pushl %ecx
    pushl %edx
    pushl %eax
    call isr_common_handler
    addl $12, %esp

    /* restore saved registers */
    popl %edx
    popl %ecx
    popl %eax

    ret
