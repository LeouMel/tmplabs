%include "abi.inc"

section .text
global hash_v

hash_v:
    mov  r10, ARG1
    mov  r11, ARG2
    mov  ecx, 5381
.loop:
    test r11, r11
    jz   .done
    movzx eax, byte [r10]
    mov  edx, ecx
    shl  ecx, 5
    add  ecx, edx
    add  ecx, eax
    inc  r10
    dec  r11
    jmp  .loop
.done:
    mov  eax, ecx
    ret