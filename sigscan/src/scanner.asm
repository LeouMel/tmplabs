bits 64
default rel
global find_sig, scan_file, scan_dir, count_sig
extern report_result
%define BLOCK 65536
%define MAXSIG 256
%define PATH_CAP 4096
%define DIR_CAP 8192

section .bss
; Отдельные буферы: другой вызов scan_file не затирает записи каталога.
file_buf: resb BLOCK + MAXSIG
dir_buf:  resb DIR_CAP
path_buf: resb PATH_CAP

section .text
; rdi = B, rsi = n, rdx = S, rcx = m. Результат: первое i либо -1.
find_sig:
    test rcx, rcx
    jle .miss
    test rsi, rsi
    js .miss
    cmp rsi, rcx
    jb .miss
    sub rsi, rcx                 ; последнее возможное начало
    xor r9d, r9d
.candidate:
    xor r10d, r10d
    lea r8, [rdi+r9]
.compare:
    mov al, [r8+r10]
    cmp al, [rdx+r10]
    jne .next
    inc r10
    cmp r10, rcx
    jb .compare
    mov rax, r9
    ret
.next:
    inc r9
    cmp r9, rsi
    jbe .candidate
.miss:
    mov rax, -1
    ret

; Оба режима используют одно потоковое чтение. Введён лимит m <= MAXSIG.
scan_file:
    xor eax, eax
    jmp stream
count_sig:
    mov eax, 1
stream:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    sub rsp, 24                  ; [rsp] режим, [rsp+8] счётчик, [rsp+16] результат
    mov [rsp], rax
    mov qword [rsp+8], 0
    mov r13, rsi                 ; адрес сигнатуры
    mov r14, rdx                 ; m
    test r14, r14
    jle .fail
    cmp r14, MAXSIG
    ja .fail
    mov eax, 2                   ; open(path,O_RDONLY)
    xor esi, esi
    xor edx, edx
    syscall
    test rax, rax
    js .fail
    mov r12, rax
    xor r15d, r15d               ; начальное смещение окна в файле
    xor ebx, ebx                 ; байтов в окне
.read:
    xor eax, eax                 ; read(fd,buf+хвост,BLOCK)
    mov rdi, r12
    lea rsi, [file_buf]
    add rsi, rbx
    mov edx, BLOCK
    syscall
    cmp rax, -4                  ; EINTR
    je .read
    test rax, rax
    js .ioerror
    jz .end
    add rbx, rax
    xor ebp, ebp                 ; позиция возобновления поиска
.search:
    lea rdi, [file_buf]
    add rdi, rbp
    mov rsi, rbx
    sub rsi, rbp
    mov rdx, r13
    mov rcx, r14
    call find_sig
    test rax, rax
    js .carry
    add rax, rbp
    cmp qword [rsp], 0
    jne .more
    add rax, r15
    jmp .close
.more:
    inc qword [rsp+8]
    lea rbp, [rax+1]             ; учитывать пересекающиеся совпадения
    jmp .search
.carry:
    cmp rbx, r14
    jb .read                     ; короткое чтение, сохраняем всё
    lea rcx, [r14-1]
    sub rbx, rcx
    add r15, rbx
    lea rdi, [file_buf]
    lea rsi, [rdi+rbx]
    mov rbx, rcx
    rep movsb                    ; перенос m-1 последних байтов
    jmp .read
.end:
    mov rax, -1
    cmp qword [rsp], 0
    cmovne rax, [rsp+8]
    jmp .close
.ioerror:
    mov rax, -2
.close:
    mov [rsp+16], rax
    mov rdi, r12
    mov eax, 3
    syscall
    test rax, rax
    js .fail
    mov rax, [rsp+16]
    jmp .done
.fail:
    mov rax, -2
.done:
    add rsp, 24
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

; Один уровень. rbx = запись, rbp = конец блока, r15 = число файлов с меткой.
scan_dir:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    sub rsp, 8
    mov r13, rsi
    mov r14, rdx
    xor r15d, r15d
    lea r8, [path_buf]
    xor ecx, ecx
.prefix:
    cmp ecx, PATH_CAP-2
    jae .bad
    mov al, [rdi+rcx]
    test al, al
    jz .slash
    mov [r8+rcx], al
    inc ecx
    jmp .prefix
.slash:
    test ecx, ecx
    jz .bad
    cmp byte [r8+rcx-1], '/'
    je .open
    mov byte [r8+rcx], '/'
    inc ecx
.open:
    mov [rsp], rcx
    mov eax, 2
    mov esi, 0x10000             ; O_DIRECTORY
    xor edx, edx
    syscall
    test rax, rax
    js .bad
    mov r12, rax
.block:
    mov eax, 217                 ; getdents64
    mov rdi, r12
    lea rsi, [dir_buf]
    mov edx, DIR_CAP
    syscall
    cmp rax, -4
    je .block
    test rax, rax
    js .err
    jz .close
    lea rbx, [dir_buf]
    lea rbp, [rbx+rax]
.entry:
    cmp byte [rbx+18], 8         ; DT_REG
    jne .next
    lea rsi, [rbx+19]
    lea rdi, [path_buf]
    mov rcx, [rsp]
.copy:
    cmp ecx, PATH_CAP
    jae .long
    lodsb
    mov [rdi+rcx], al
    inc ecx
    test al, al
    jnz .copy
    mov rsi, r13
    mov rdx, r14
    call scan_file
    test rax, rax
    js .report
    inc r15
.report:
    lea rdi, [path_buf]
    mov rsi, rax
    call report_result wrt ..plt
    jmp .next
.long:
    lea rdi, [rbx+19]
    mov rsi, -2
    call report_result wrt ..plt
.next:
    movzx eax, word [rbx+16]     ; d_reclen
    add rbx, rax
    cmp rbx, rbp
    jb .entry
    jmp .block
.err:
    mov r15, -1
.close:
    mov rdi, r12
    mov eax, 3
    syscall
    test rax, rax
    js .bad
    mov rax, r15
    jmp .done
.bad:
    mov rax, -1
.done:
    add rsp, 8
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
section .note.GNU-stack noalloc noexec nowrite progbits
