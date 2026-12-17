cmake_minimum_required(VERSION 4.3)
<<<<<<< HEAD
project(libiribibiri)

set(CMAKE_CXX_STANDARD 20)

add_library(MathLib SHARED MathLib.cpp MathLib.h)
target_compile_definitions(MathLib PRIVATE MATHLIB_EXPORTS)

add_library(ArrayLib SHARED ArrayLib.cpp ArrayLib.h)
target_compile_definitions(ArrayLib PRIVATE ARRAYLIB_EXPORTS)

add_executable(libiribibiri main.cpp)

target_link_libraries(libiribibiri PRIVATE MathLib ArrayLib)
=======
project(BinarTree)

set(CMAKE_CXX_STANDARD 17)

add_executable(BinarTree main.cpp)
>>>>>>> bb3cdd546d40bc200383afb26453d38da9a5df2b
