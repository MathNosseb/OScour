[BITS 32]

section .text.entry

extern __bss_start
extern __bss_end
extern kernel_main
global _start

_start:
    mov eax, __bss_start
    mov ecx, __bss_end
    jmp fill

fill:
    mov byte [eax], 0
    add eax, 1
    cmp eax, ecx
    jb fill
    jmp kernel_main
