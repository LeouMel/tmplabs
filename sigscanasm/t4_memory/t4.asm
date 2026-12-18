%include "abi.inc"

section .rodata
hex_digits db "0123456789abcdef"

section .text
global arr_sum
global my_strlen
global xor_buf
global to_hex

arr_sum:
    xor  eax, eax
    xor  r10d, r10d
.loop:
    cmp  r10, ARG2
    jae  .done
    movsxd r11, dword [ARG1 + r10*4]
    add  rax, r11
    inc  r10
    jmp  .loop
.done:
    ret

my_strlen:
    mov  r10, ARG1
.loop:
    cmp  byte [r10], 0
    je   .done
    inc  r10
    jmp  .loop
.done:
    mov  rax, r10
    sub  rax, ARG1
    ret

xor_buf:
    movzx eax, ARG3b
    xor   r10, r10
.loop:
    cmp   r10, ARG2
    jae   .done
    xor   byte [ARG1 + r10], al
    inc   r10
    jmp   .loop
.done:
    ret

to_hex:
    mov  r10, ARG1
    mov  r11, ARG2
    mov  r9,  ARG3
    lea  r8, [rel hex_digits]
.loop:
    test r11, r11
    jz   .done
    movzx eax, byte [r10]
    mov   ecx, eax
    shr   eax, 4
    movzx edx, byte [r8 + rax]
    mov   [r9], dl
    and   ecx, 0x0F
    movzx eax, byte [r8 + rcx]
    mov   [r9 + 1], al
    add   r9, 2
    inc   r10
    dec   r11
    jmp   .loop
.done:
    mov   byte [r9], 0
    ret