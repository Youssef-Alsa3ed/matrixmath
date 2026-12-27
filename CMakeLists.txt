cmake_minimum_required(VERSION 3.10)

project(matrixmath)

add_executable(matrixmath
    src/main.cpp
    src/cmplx.cpp
    src/matrix.cpp
)

add_executable(test_cmplx_zyad
    tests/test_cmplx_zyad.cpp
    src/cmplx.cpp
)

add_executable(test_matrix_mohamed
    tests/test_matrix_mohamed.cpp
    src/matrix.cpp
    src/cmplx.cpp
)

add_executable(test_matrix_youssef
    tests/test_matrix_youssef.cpp
    src/matrix.cpp
    src/cmplx.cpp
)

add_executable(test_parsing_islam_karim
    tests/test_parsing_islam_karim.cpp
    src/matrix.cpp
    src/cmplx.cpp
)

add_executable(test_main_amr
    tests/test_main_amr.cpp
    src/matrix.cpp
    src/cmplx.cpp
)
