global loader
extern kmain

;constantes 

MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -MAGIC_NUMBER


; asigna la pila

KERNEL_STACK_SIZE equ 4096

section .bss 
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE


; parte ejecutable 

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov eax, 0xCAFEBABE
    mov esp, kernel_stack + KERNEL_STACK_SIZE
    


;argumentos y llamados a c

call kmain



.loop:
    jmp .loop
