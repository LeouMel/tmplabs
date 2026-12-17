cmake_minimum_required(VERSION 3.20)
project(asm_lab CXX)

# Номер варианта (1..10) — замените на свой
set(VARIANT 1)

# Подключаем NASM
enable_language(ASM_NASM)

# Флаги NASM: 64-битный режим, синтаксис Intel, подключение common/
set(CMAKE_ASM_NASM_FLAGS "-f elf64 -g -F dwarf -I${CMAKE_SOURCE_DIR}/common")
# Для Windows (MinGW) формат объектных файлов обычно win64:
if(WIN32)
    set(CMAKE_ASM_NASM_FLAGS "-f win64 -g -F dwarf -I${CMAKE_SOURCE_DIR}/common")
endif()

# C++17 (в методичке используются <cstdint>, int32_t, uint64_t и т.п.)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Передаём номер варианта в C++ как макрос
add_compile_definitions(VARIANT=${VARIANT})

# include-путь для common/check.hpp и common/abi.inc
include_directories(${CMAKE_SOURCE_DIR}/common)

# ---------- Задание 1: только C++ (дизассемблер) ----------
add_executable(t1_disasm
    t1_disasm/main.cpp
)

# ---------- Задание 2 ----------
add_executable(t2_first
    t2_first/main.cpp
    t2_first/functions.asm   # замените на реальные имена .asm из заготовки
)

# ---------- Задание 3 ----------
add_executable(t3_branches
    t3_branches/main.cpp
    t3_branches/functions.asm
)

# ---------- Задание 4 ----------
add_executable(t4_memory
    t4_memory/main.cpp
    t4_memory/functions.asm
)

# ---------- Задание 5 ----------
add_executable(t5_stack
    t5_stack/main.cpp
    t5_stack/functions.asm
)