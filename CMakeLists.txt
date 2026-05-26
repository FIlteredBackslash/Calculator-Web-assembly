cmake_minimum_required(VERSION 3.16)

# Project name
project(Calculator_Backend)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Tell the compiler where to find header files
include_directories(include)

# Define executable and its source files
add_executable(calculator
    src/main.cpp
    src/token.cpp
    src/parser.cpp
    src/error.cpp
)
