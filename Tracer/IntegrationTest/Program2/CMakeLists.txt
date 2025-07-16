cmake_minimum_required(VERSION 3.2)

project(integration-test-program2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(program2 "Main.cpp")

target_compile_options(program2 PRIVATE
    -g
    -gdwarf-4
    -O0
    -no-pie
)