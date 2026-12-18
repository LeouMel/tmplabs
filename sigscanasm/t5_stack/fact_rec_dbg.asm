%include "abi.inc"

extern dbg_level

section .text
global fact_rec_dbg

fact_rec_dbg:
    push rbp
    mov  rbp, rsp
    push rbx
    sub  rsp, 8 + SHADOW

    mov  rbx, ARG1

    mov  rcx, rbx
    mov  rdx, rsp
    mov  r8,   rbp
    call dbg_level

    mov  eax, 1
    cmp  rbx, 1
    jbe  .done
    lea  ARG1, [rbx - 1]
    call fact_rec_dbg
    imul rax, rbx
.done:
    mov  rbx, [rbp - 8]
    mov  rsp, rbp
    pop  rbp
    ret