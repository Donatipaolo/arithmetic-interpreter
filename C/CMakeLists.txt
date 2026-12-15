cmake_minimum_required(VERSION 3.16)

project(interpreter
    VERSION 1.0
    LANGUAGES C
)

# Standard C
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Default to Debug for easier debugging when no build type is specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# File sorgenti
add_executable(interpreter
    src/main.c
    src/lexer.c
    src/parser.c
    src/evaluator.c
    src/types.c
)

# Directory degli header
target_include_directories(interpreter
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/headers
)

# Warning del compilatore
if(MSVC)
    target_compile_options(interpreter PRIVATE /W4)
else()
    target_compile_options(interpreter PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()