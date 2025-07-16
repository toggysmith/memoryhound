cmake_minimum_required(VERSION 3.2)

project(integration-test-program1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(program1 "Main.cpp")
add_library(program1-sharedlib1 SHARED "SharedLib1.cpp")
add_library(program1-sharedlib2 SHARED "SharedLib2.cpp")

target_compile_options(program1 PRIVATE
    -g
    -gdwarf-4
    -O0
    -no-pie
)
target_link_libraries(program1 PRIVATE program1-sharedlib1)