; gdt.S -- load GDTR and reload segments
; NASM syntax
global gdt_flush
extern gp    ; the gdt_ptr defined in C (symbol name 'gp')

section .text

gdt_flush:
    ; load the GDTR with the address in 'gp'
    lgdt [gp]

    ; reload data segment registers with selector 0x10 (kernel data)
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; far jump to reload CS with selector 0x08 (kernel code)
    ; NASM supports "jmp seg:offset" syntax
    jmp 0x08:flush_cs

flush_cs:
    ret

