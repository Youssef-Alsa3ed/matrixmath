// Owner: Mohamed Hussein ElSayed (Matrix::inverse & Matrix::power)
// Tests: Matrix::inverse, Matrix::power
// Compile & run:
//   g++ tests/test_matrix_mohamed.cpp src/matrix.cpp src/cmplx.cpp -o build/test_matrix_mohamed && ./build/test_matrix_mohamed

#include "../src/include/matrix.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

using matrixlib::Matrix;

static bool near(double a, double b, double tol = 1e-9) {
    return std::fabs(a - b) < tol;
}

static bool cmplx_near(const cmplx& a, const cmplx& b, double tol = 1e-9) {
    return near(a.real(), b.real(), tol) && near(a.imag(), b.imag(), tol);
}

static bool matrix_near(const Matrix& a, const Matrix& b, double tol = 1e-9) {
    if (a.rows() != b.rows() || a.columns() != b.columns()) {
        return false;
    }
    for (int i = 0; i < a.rows(); ++i) {
        for (int j = 0; j < a.columns(); ++j) {
            if (!cmplx_near(a.at(i, j), b.at(i, j), tol)) {
                return false;
            }
        }
    }
    return true;
}

static Matrix identity(int n) {
    std::vector<cmplx> data(static_cast<std::size_t>(n) * n, cmplx(0.0, 0.0));
    for (int i = 0; i < n; ++i) {
        data[i * n + i] = cmplx(1.0, 0.0);
    }
    return Matrix(n, n, data);
}

int main() {
    // --- Matrix::inverse() ---

    // 1x1 real and complex
    Matrix m1r(1, 1, {cmplx(2.0)});
    assert(matrix_near(m1r.inverse(), Matrix(1, 1, {cmplx(0.5)})));

    Matrix m1c(1, 1, {cmplx(0.0, 1.0)});
    assert(matrix_near(m1c.inverse(), Matrix(1, 1, {cmplx(0.0, -1.0)})));

    // 2x2 real
    Matrix m2(2, 2, {cmplx(4), cmplx(7), cmplx(2), cmplx(6)});
    Matrix m2_inv_expected(2, 2, {cmplx(0.6), cmplx(-0.7), cmplx(-0.2), cmplx(0.4)});
    Matrix m2_inv = m2.inverse();
    assert(matrix_near(m2_inv, m2_inv_expected));
    assert(matrix_near(m2 * m2_inv, identity(2)));
    assert(matrix_near(m2_inv * m2, identity(2)));

    // 2x2 requiring partial pivoting
    Matrix swap_mat(2, 2, {cmplx(0), cmplx(1), cmplx(1), cmplx(0)});
    assert(matrix_near(swap_mat.inverse(), swap_mat));

    Matrix pivot_mat(2, 2, {cmplx(0), cmplx(2), cmplx(1), cmplx(3)});
    Matrix pivot_inv = pivot_mat.inverse();
    assert(matrix_near(pivot_inv, Matrix(2, 2, {cmplx(-1.5), cmplx(1), cmplx(0.5), cmplx(0)})));
    assert(matrix_near(pivot_mat * pivot_inv, identity(2)));

    // 3x3 real
    Matrix m3(3, 3, {
        cmplx(2), cmplx(1), cmplx(1),
        cmplx(1), cmplx(3), cmplx(2),
        cmplx(1), cmplx(0), cmplx(0)
    });
    Matrix m3_inv = m3.inverse();
    assert(matrix_near(m3 * m3_inv, identity(3)));
    assert(matrix_near(m3_inv * m3, identity(3)));

    // 2x2 complex
    Matrix m2c(2, 2, {cmplx(1, 1), cmplx(1), cmplx(0), cmplx(1, -1)});
    Matrix m2c_inv = m2c.inverse();
    assert(matrix_near(m2c * m2c_inv, identity(2)));
    assert(matrix_near(m2c_inv * m2c, identity(2)));

    // Identity inverse equals identity
    assert(matrix_near(identity(3).inverse(), identity(3)));

    // Non-square throws std::logic_error
    Matrix rect(2, 3, {cmplx(1), cmplx(2), cmplx(3), cmplx(4), cmplx(5), cmplx(6)});
    bool threw = false;
    try {
        (void)rect.inverse();
    } catch (const std::logic_error&) {
        threw = true;
    }
    assert(threw);

    // Zero matrix throws std::runtime_error
    Matrix zero(2, 2);
    threw = false;
    try {
        (void)zero.inverse();
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    // Singular matrix throws std::runtime_error
    Matrix singular(2, 2, {cmplx(1), cmplx(2), cmplx(2), cmplx(4)});
    threw = false;
    try {
        (void)singular.inverse();
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    // --- Matrix::power(int) ---

    Matrix a(2, 2, {cmplx(1), cmplx(2), cmplx(3), cmplx(4)});

    // Exponent 0 -> identity (invertible and singular)
    assert(matrix_near(a.power(0), identity(2)));
    assert(matrix_near(singular.power(0), identity(2)));

    // Exponent 1 -> original matrix
    assert(matrix_near(a.power(1), a));

    // Positive even and odd exponents
    Matrix a2 = a.power(2);
    Matrix a3 = a.power(3);
    assert(matrix_near(a2, Matrix(2, 2, {cmplx(7), cmplx(10), cmplx(15), cmplx(22)})));
    assert(matrix_near(a3, Matrix(2, 2, {cmplx(37), cmplx(54), cmplx(81), cmplx(118)})));
    assert(matrix_near(a.power(5), a2 * a3));

    // Complex matrix powers
    Matrix ci(2, 2, {cmplx(0, 1), cmplx(0), cmplx(0), cmplx(0, 1)});
    assert(matrix_near(ci.power(2), Matrix(2, 2, {cmplx(-1), cmplx(0), cmplx(0), cmplx(-1)})));
    assert(matrix_near(ci.power(4), identity(2)));

    // Negative exponents
    assert(matrix_near(a.power(-1), a.inverse()));
    assert(matrix_near(a.power(2) * a.power(-2), identity(2)));

    // Non-square throws std::logic_error
    threw = false;
    try {
        (void)rect.power(2);
    } catch (const std::logic_error&) {
        threw = true;
    }
    assert(threw);

    // Negative exponent on singular matrix throws std::runtime_error
    threw = false;
    try {
        (void)singular.power(-1);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    std::cout << "Mohamed (Matrix inverse & power) tests passed!\n";
    return 0;
}
