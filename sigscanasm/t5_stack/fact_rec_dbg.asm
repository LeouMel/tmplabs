; fact_rec_dbg.asm - ОТЛАДОЧНАЯ копия fact_rec.asm для исследования стека.
; Отличается от оригинала ровно одной вставкой: после "mov rbx, ARG1"
; вызывается C++-хелпер dbg_level(n, rsp, rbp), который печатает реальные
; адреса каждого уровня рекурсии. Раскладка кадра НЕ изменена:
; push rbp / mov rbp,rsp / push rbx / sub rsp, 8+SHADOW - как в оригинале.

%include "abi.inc"

extern dbg_level            ; void dbg_level(uint64_t n, uint64_t rsp, uint64_t rbp)

section .text
global fact_rec_dbg

; uint64_t fact_rec_dbg(uint64_t n)
fact_rec_dbg:
    push rbp              ; пролог (идентичен оригиналу)
    mov  rbp, rsp
    push rbx
    sub  rsp, 8 + SHADOW

    mov  rbx, ARG1        ; n переживёт рекурсивный вызов в RBX

; --- ОТЛАДОЧНАЯ ВСТАВКА (её нет в оригинале) ---
    mov  rcx, rbx         ; arg1 = n этого уровня
    mov  rdx, rsp         ; arg2 = RSP после пролога (низ кадра)
    mov  r8,   rbp        ; arg3 = RBP (= входной RSP - 8)
    call dbg_level         ; печать реальных адресов уровня
; --- КОНЕЦ ВСТАВКИ ---

    mov  eax, 1           ; результат по умолчанию = 1 (для n <= 1)
    cmp  rbx, 1
    jbe  .done            ; n <= 1 -> 0! = 1! = 1, рекурсия не нужна
    lea  ARG1, [rbx - 1] ; первый аргумент для вызова: n-1
    call fact_rec_dbg      ; rax = (n-1)! - рекурсивный вызов!
    imul rax, rbx         ; rax = n * (n-1)! = n!
.done:
    mov  rbx, [rbp - 8]   ; восстанавливаем RBX этого уровня
    mov  rsp, rbp          ; эпилог: возвращаем RSP как было
    pop  rbp
    ret