.section .text
.code32
.globl isr_common_asm
.extern isr_common_handler

isr_common_asm:
    # Full stack on entry: CPU frame (20 bytes) + pushal (32) + errcode (4) + vector (4) = 60 bytes total
    # But we access relative to ESP: vector at [ESP+0], errcode at [ESP+4], pushal starts at [ESP+8]
    
    movl 4(%esp), %ecx    # errcode (immediate after vector on stack)
    movl 0(%esp), %edx    # Wait, no—ESP points to return addr on call, but args are below.
    # Better: Since call pushes return addr, adjust for that.
    
    # Corrected: From entry, ESP points to return addr; args are at 4(%esp)=regs, 8=vector, 12=errcode? Wait, let's recalibrate.
    # Stub calls with: push regs_ptr, push vector, push errcode; call --> stack: [return] | regs | vector | errcode
    # So: errcode at 12(%esp), vector at 8(%esp), regs at 4(%esp)

    movl 12(%esp), %edx   # errcode
    movl 8(%esp), %ecx    # vector
    movl 4(%esp), %eax    # regs_ptr

    pushl %edx            # errcode
    pushl %ecx            # vector
    pushl %eax            # regs (already on stack? No—push copy)
    call isr_common_handler
    addl $12, %esp        # Clean 3 args *4

    ret                   # Return to stub, which cleans vector/errcode and iret
