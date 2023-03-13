cmake_minimum_required(VERSION 3.10)
project(HighPerformanceMatrixMul)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(matrix_mul src/main.cpp src/naive.cpp src/transposed.cpp src/blocked.cpp src/simd.cpp src/parallel.cpp)

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(matrix_mul PUBLIC OpenMP::OpenMP_CXX)
endif()

if(MSVC)
    target_compile_options(matrix_mul PRIVATE /arch:AVX2)
else()
    target_compile_options(matrix_mul PRIVATE -mavx2 -mfma)
endif()

add_executable(matrix_mul_test tests/test_matrix_mul.cpp src/naive.cpp src/transposed.cpp src/blocked.cpp src/simd.cpp src/parallel.cpp)
if(OpenMP_CXX_FOUND)
    target_link_libraries(matrix_mul_test PUBLIC OpenMP::OpenMP_CXX)
endif()
if(MSVC)
    target_compile_options(matrix_mul_test PRIVATE /arch:AVX2)
else()
    target_compile_options(matrix_mul_test PRIVATE -mavx2 -mfma)
endif()
