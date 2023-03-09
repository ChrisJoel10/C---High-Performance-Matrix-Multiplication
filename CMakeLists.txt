cmake_minimum_required(VERSION 3.10)
project(HighPerformanceMatrixMul)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(matrix_mul src/main.cpp src/naive.cpp src/transposed.cpp src/blocked.cpp)
