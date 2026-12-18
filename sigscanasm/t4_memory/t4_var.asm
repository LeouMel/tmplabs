%include "abi.inc"

section .text
global count_byte

count_byte:
    mov  r10, ARG1
    mov  r11, ARG2
    movzx ecx, ARG3b
    xor  eax, eax
.loop:
    test r11, r11
    jz   .done
    cmp  cl, byte [r10]
    je   .found
.next:
    inc  r10
    dec  r11
    jmp  .loop
.found:
    inc  rax
    jmp  .next
.done:
    ret