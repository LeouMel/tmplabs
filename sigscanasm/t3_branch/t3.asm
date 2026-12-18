%include "abi.inc"

section .text
global my_abs
global max3
global gcd
global checked_add

my_abs:
    mov  rax, ARG1
    test rax, rax
    jns  .done
    neg  rax
.done:
    ret

max3:
    mov  rax, ARG1
    cmp  rax, ARG2
    cmovl rax, ARG2
    cmp  rax, ARG3
    cmovl rax, ARG3
    ret

gcd:
    mov  r10, ARG1
    mov  r11, ARG2
.loop:
    test r11, r11
    jz   .done
    xor  edx, edx
    mov  rax, r10
    div  r11
    mov  r10, r11
    mov  r11, rdx
    jmp  .loop
.done:
    mov  rax, r10
    ret

checked_add:
    mov  rax, ARG1
    add  rax, ARG2
    jo   .overflow
    mov  [ARG3], rax
    mov  eax, 1
    ret
.overflow:
    xor  eax, eax
    ret