%include "abi.inc"

section .text
global sum3
global mul10
global low32
global sext32
global poly

sum3:
    mov  rax, ARG1
    add  rax, ARG2
    add  rax, ARG3
    ret

mul10:
    mov  rax, ARG1
    lea  rax, [rax + rax*4]
    shl  rax, 1
    ret

low32:
    mov  eax, ARG1d
    ret

sext32:
    movsxd rax, ARG1d
    ret

POLY_A equ 3
POLY_B equ -5
POLY_C equ 7

poly:
    mov  rax, ARG1
    imul rax, rax
    imul rax, POLY_A
    mov  r10, ARG1
    imul r10, POLY_B
    add  rax, r10
    add  rax, POLY_C
    ret