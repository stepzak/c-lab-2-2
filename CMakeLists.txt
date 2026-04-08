cmake_minimum_required(VERSION 3.30)
project(c_lab_sorts C)

set(CMAKE_C_STANDARD 23)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -march=native")

add_subdirectory(external/c_cli_lib)

add_executable(c_lab_sorts src/main.c
        src/bisort.c
        include/bisort.h
        include/vector.h
        include/likely_unlikely.h
        include/vector_item.h
        src/vector_item.c
        include/item.h
        src/item.c
        include/table.h
        src/table.c
        include/helpers.h
        src/helpers.c
        external/c_cli_lib/include/cli/cli.h)

target_link_libraries(c_lab_sorts PRIVATE c_cli_lib)
