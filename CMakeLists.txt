cmake_minimum_required(VERSION 3.16)

project(ProjectTwo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(WARNINGS_AS_ERRORS  ON)
option(ENABLE_SANITIZERS ON)

add_executable(ProjectTwo ProjectTwo.cpp)

target_compile_options(ProjectTwo PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wnon-virtual-dtor
    -Wold-style-cast
    -Wcast-align
    -Wunused
    -Woverloaded-virtual
    -Wconversion
    -Wsign-conversion
    -Wnull-dereference
    -Wdouble-promotion
    -Wformat=2
    -Wimplicit-fallthrough
    -Wundef
    -Wuninitialized
    -Wswitch-enum
    -Wunreachable-code-aggressive
    -D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE
    -DCMAKE_BUILD_TYPE=Debug
    $<$<BOOL:${WARNINGS_AS_ERRORS}>:-Werror>
    $<$<BOOL:${ENABLE_SANITIZERS}>:-fsanitize=address,undefined>
    $<$<BOOL:${ENABLE_SANITIZERS}>:-fsanitize-address-use-after-scope>
    $<$<BOOL:${ENABLE_SANITIZERS}>:-fno-omit-frame-pointer>
    $<$<BOOL:${ENABLE_SANITIZERS}>:-fno-optimize-sibling-calls>
    $<$<BOOL:${ENABLE_SANITIZERS}>:-g>
)

target_link_options(ProjectTwo PRIVATE
    $<$<BOOL:${ENABLE_SANITIZERS}>:-fsanitize=address,undefined>
)
