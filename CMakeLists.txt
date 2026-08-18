cmake_minimum_required(VERSION 3.16)

project(LLVM_Custom_Language)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(compiler
    src/main.cpp
    src/lexer/lexer.cpp
)