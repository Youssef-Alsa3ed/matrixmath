# MatrixLib — CSE231s Final Project

A simple C++ command-line calculator (`matrixmath`) for performing arithmetic and linear algebra operations on matrices of complex numbers.

- **Course:** CSE231s – Computer Programming (Fall 2026)
- **Department:** Computer and Systems Department, Faculty of Engineering, Ain Shams University
- **Program:** Sophomore Electrical – Specialized Programs

## Team Members

| Name | ID |
| --- | --- |
| Youssef Sayed Alsaeed | 2500681 |
| Islam Khaled Ibrahim | 2500136 |
| Mohamed Hussein ElSayed | 2500927 |
| Karim Ahmed Hassen | 2500446 |
| Amr Ahmed Ghoniem | 2500434 |
| Zyad Mohamed Mostafa | 2500326 |

## Features

- Supports complex number elements (`re`, `im`, e.g., `3`, `-i`, `1+2i`, `4-3i`)
- Binary operations: `+`, `-`, `*`, `/`
- Matrix power: `^` (positive, zero, or negative integer exponent)
- Unary operations: `T` (transpose), `D` (determinant), `I` (inverse)

## Project Structure

```text
matrixlib/
├── CMakeLists.txt
└── src/
    ├── main.cpp
    ├── cmplx.cpp
    ├── matrix.cpp
    └── include/
        ├── cmplx.h
        └── matrix.h
```

## UML Class Diagram

```mermaid
classDiagram
    direction TB

    class MainModule["main.cpp (CLI & Parser)"] {
        <<module>>
        +main() int
        +parse_input(input: const string&, success: int&) Matrix
        +parse_element(element: const string&, success: int&) cmplx
        +parse_double(s: const string&, out: double&) bool
        +parse_imag(s: const string&, out: double&) bool
        +parse_int(s: const string&, out: int&) bool
        +trim(s: const string&) string
    }

    namespace matrixlib {
        class Matrix {
            -int rows_
            -int columns_
            -vector~cmplx~ data_
            +Matrix(rows: int, columns: int)
            +Matrix(rows: int, columns: int, data: vector~cmplx~)
            +rows() int
            +columns() int
            +size() int
            +at(row: int, column: int) const cmplx&
            +operator+(other: const Matrix&) Matrix
            +operator-(other: const Matrix&) Matrix
            +operator*(other: const Matrix&) Matrix
            +operator/(other: const Matrix&) Matrix
            +operator*=(other: const Matrix&) Matrix&
            +operator/=(other: const Matrix&) Matrix&
            +transpose() Matrix
            +determinant() cmplx
            +inverse() Matrix
            +power(exponent: int) Matrix
            +friend operator≪(os: ostream&, matrix: const Matrix&) ostream&
        }
    }

    class cmplx {
        -double re
        -double im
        +cmplx(r: double = 0.0, i: double = 0.0)
        +real() double
        +imag() double
        +operator+(other: const cmplx&) cmplx
        +operator-(other: const cmplx&) cmplx
        +operator*(other: const cmplx&) cmplx
        +operator/(other: const cmplx&) cmplx
        +operator*=(other: const cmplx&) cmplx&
        +operator/=(other: const cmplx&) cmplx&
        +operator+=(other: const cmplx&) cmplx&
        +operator-=(other: const cmplx&) cmplx&
        +operator-() cmplx
        +abs() double
        +friend operator≪(os: ostream&, c: const cmplx&) ostream&
    }

    Matrix *-- "1..*" cmplx : composes (data_)
    MainModule ..> Matrix : creates & operates on
    MainModule ..> cmplx : parses & prints
```

## Build & Run

```bash
cmake -S . -B build
cmake --build build
```

Then run the generated `matrixmath` executable from the `build/` directory.

## Usage

Input is read from `stdin`:

1. **Line 1:** First matrix in bracketed format (`[row1; row2]`), with rows separated by `;` and elements separated by spaces.
2. **Line 2:** Operation (`+`, `-`, `*`, `/`, `^`, `T`, `D`, or `I`).
3. **Line 3 (when required):** Second matrix for `+`, `-`, `*`, `/`, or an integer exponent for `^`.

Invalid input, dimension mismatches, or singular matrices print `ERROR`.

### Example

Input:

```text
[1+i 2; 3 4-i]
+
[2 1; -1 i]
```

Output:

```text
[3+i 3;2 4]
```
