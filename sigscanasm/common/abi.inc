%ifndef ABI_INC_GUARD
%define ABI_INC_GUARD

%ifidn __OUTPUT_FORMAT__,win64
    %define ARG1 rcx
    %define ARG2 rdx
    %define ARG3 r8
    %define ARG4 r9
    %define ARG1d ecx
    %define ARG2d edx
    %define ARG3d r8d
    %define ARG4d r9d
    %define ARG1b cl
    %define ARG2b dl
    %define ARG3b r8b
    %define ARG4b r9b
%else
    %define ARG1 rdi
    %define ARG2 rsi
    %define ARG3 rdx
    %define ARG4 rcx
    %define ARG1d edi
    %define ARG2d esi
    %define ARG3d edx
    %define ARG4d ecx
    %define ARG1b dil
    %define ARG2b sil
    %define ARG3b dl
    %define ARG4b cl
%endif

; Теневая область (shadow space / home space) в Windows x64:
; вызывающая функция обязана зарезервировать 32 байта перед call,
; чтобы вызываемая могла сбросить туда свои регистры-аргументы.
%ifndef SHADOW
%define SHADOW 32
%endif

%endif ; ABI_INC_GUARD