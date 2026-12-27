#ifndef MATRIXLIB_MATRIX_H
#define MATRIXLIB_MATRIX_H

#include <cstddef>
#include <ostream>
#include <vector>

#include "cmplx.h"

namespace matrixlib {

class Matrix {
public:

    Matrix() = delete;
    Matrix(int rows, int columns);
    Matrix(int rows, int columns, std::vector<cmplx> data);

    int rows() const;
    int columns() const;
    int size() const;


    const cmplx& at(int row, int column) const;

    friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);

    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator/(const Matrix& other) const;

    Matrix& operator*=(const Matrix& other);
    Matrix& operator/=(const Matrix& other);

    Matrix transpose() const;
    cmplx determinant() const;
    Matrix inverse() const;
    Matrix power(int exponent) const;

private:
    int rows_;
    int columns_;
    std::vector<cmplx> data_;
};

} // namespace matrixlib

#endif
