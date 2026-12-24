cmake_minimum_required(VERSION 3.3)
project(CPPoliTo)

set(CMAKE_CXX_STANDARD 20)
set(GCC_COVERAGE_COMPILE_FLAGS "-Wall -Wextra")
add_compile_options(-Wall -Wextra -pedantic -fdiagnostics-color=always -Wshadow -D_GLIBCXX_ASSERTIONS -DDEBUG -ggdb3 -fmax-errors=2 -fno-sanitize-recover -Wshift-overflow=2 -Wduplicated-cond)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${GCC_COVERAGE_COMPILE_FLAGS}" )

# set stack size for recursion depth
MATH(EXPR stack_size "2048 * 1024 * 1024") # 2 Gb
set(CMAKE_EXE_LINKER_FLAGS "-Wl,--stack,${stack_size}")
