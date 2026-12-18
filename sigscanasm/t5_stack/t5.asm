%include "abi.inc"

section .text
global apply_sum
global check_integrity

extern hash_v
extern on_tamper

apply_sum:
    push rbx
    push r12
    push r13
    push r14
    push r15

    sub  rsp, SHADOW

    mov  rbx, ARG1
    mov  r12, ARG2
    mov  r13, ARG3
    xor  r14, r14
    xor  r15, r15
.loop:
    cmp  r15, r12
    jae  .done
    movsxd ARG1, dword [rbx + r15*4]
    call r13
    add  r14, rax
    inc  r15
    jmp  .loop
.done:
    mov  rax, r14

    add  rsp, SHADOW
    pop  r15
    pop  r14
    pop  r13
    pop  r12
    pop  rbx
    ret

check_integrity:
    push rbx
    sub  rsp, SHADOW

    mov  ebx, ARG3d
    call hash_v
    cmp  eax, ebx
    je   .ok

    mov  ARG1, rax
    mov  ARG2, rbx
    call on_tamper
    xor  eax, eax
    add  rsp, SHADOW
    pop  rbx
    ret

.ok:
    mov  eax, 1
    add  rsp, SHADOW
    pop  rbx
    ret