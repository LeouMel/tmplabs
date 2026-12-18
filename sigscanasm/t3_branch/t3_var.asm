%include "abi.inc"

section .text
global t3_var

t3_var:
    mov  rax, 1
    mov  r10, 2
.loop:
    cmp  r10, ARG1
    ja   .done
    mul  r10
    jc   .overflow
    inc  r10
    jmp  .loop
.done:
    ret
.overflow:
    xor  eax, eax
    ret