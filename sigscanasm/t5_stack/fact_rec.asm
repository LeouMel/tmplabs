%include "abi.inc"

section .text
global fact_rec

fact_rec:
    push rbp
    mov  rbp, rsp
    push rbx
    sub  rsp, 8 + SHADOW

    mov  rbx, ARG1
    mov  eax, 1
    cmp  rbx, 1
    jbe  .done
    lea  ARG1, [rbx - 1]
    call fact_rec
    imul rax, rbx
.done:
    mov  rbx, [rbp - 8]
    mov  rsp, rbp
    pop  rbp
    ret