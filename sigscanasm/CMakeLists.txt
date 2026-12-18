cmake_minimum_required(VERSION 3.20)
project(asm_lab CXX)

set(VARIANT 1)

enable_language(ASM_NASM)

if(WIN32)
    set(CMAKE_ASM_NASM_OBJECT_FORMAT win64)
else()
    set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
endif()

set(CMAKE_ASM_NASM_FLAGS "-g -F dwarf -I${CMAKE_SOURCE_DIR}/common")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_definitions(VARIANT=${VARIANT})
include_directories(${CMAKE_SOURCE_DIR}/common)

add_executable(t1_disasm
        t1_disasm/main.cpp
)

add_executable(t2_first
        t2_first/main.cpp
        t2_first/functions.asm
)

add_executable(t3_branches
        t3_branches/main.cpp
        t3_branches/t3.asm
        t3_branches/t3_var.asm
)

add_executable(t4_memory
        t4_memory/main.cpp
        t4_memory/t4.asm
        t4_memory/t4_var.asm
)

add_executable(t5_stack
        t5_stack/main.cpp
        t5_stack/t5.asm
        t5_stack/t5_var.asm
        t5_stack/fact_rec.asm
)

add_executable(t5_dbg
        t5_stack/dbg_main.cpp
        t5_stack/fact_rec_dbg.asm
)