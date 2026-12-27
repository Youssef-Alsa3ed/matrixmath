// Owner: Youssef Sayed Alsaeed (Matrix core, transpose & determinant)
// Tests: Matrix constructors, rows, columns, size, at, <<, +, -, *, /, *=, /=, transpose, determinant
// Compile & run:
//   g++ tests/test_matrix_youssef.cpp src/matrix.cpp src/cmplx.cpp -o build/test_matrix_youssef && ./build/test_matrix_youssef

#include "../src/include/matrix.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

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

static std::string to_str(const Matrix& m) {
    std::ostringstream oss;
    oss << m;
    return oss.str();
}

int main() {
    bool threw = false;

    // Constructor Matrix(rows, cols) - zero initialization
    Matrix z(2, 3);
    assert(z.rows() == 2 && z.columns() == 3 && z.size() == 6);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            assert(cmplx_near(z.at(i, j), cmplx(0.0, 0.0)));
        }
    }

    // Invalid dimensions throw std::invalid_argument
    threw = false;
    try { Matrix bad(0, 2); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    threw = false;
    try { Matrix bad(2, -1); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // Constructor Matrix(rows, cols, data)
    Matrix m(2, 2, {cmplx(1, 1), cmplx(2), cmplx(3), cmplx(4, -1)});
    assert(m.rows() == 2 && m.columns() == 2 && m.size() == 4);
    assert(cmplx_near(m.at(0, 0), cmplx(1, 1)));
    assert(cmplx_near(m.at(1, 1), cmplx(4, -1)));

    threw = false;
    try { Matrix bad(0, 1, {}); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    threw = false;
    try { Matrix bad(2, 2, {cmplx(1), cmplx(2)}); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // at() out of range throws std::out_of_range
    threw = false;
    try { (void)m.at(-1, 0); } catch (const std::out_of_range&) { threw = true; }
    assert(threw);
    threw = false;
    try { (void)m.at(2, 0); } catch (const std::out_of_range&) { threw = true; }
    assert(threw);
    threw = false;
    try { (void)m.at(0, 2); } catch (const std::out_of_range&) { threw = true; }
    assert(threw);

    // operator<<
    assert(to_str(m) == "[1+i 2;3 4-i]");
    assert(to_str(Matrix(1, 1, {cmplx(5)})) == "[5]");

    // operator+ and operator-
    Matrix n(2, 2, {cmplx(2), cmplx(1), cmplx(-1), cmplx(0, 1)});
    assert(matrix_near(m + n, Matrix(2, 2, {cmplx(3, 1), cmplx(3), cmplx(2), cmplx(4)})));
    assert(matrix_near(m - n, Matrix(2, 2, {cmplx(-1, 1), cmplx(1), cmplx(4), cmplx(4, -2)})));

    Matrix r23(2, 3, {cmplx(1), cmplx(2), cmplx(3), cmplx(4), cmplx(5), cmplx(6)});
    threw = false;
    try { (void)(m + r23); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    threw = false;
    try { (void)(m - r23); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // operator* (square, rectangular, complex)
    Matrix a(2, 2, {cmplx(1), cmplx(2), cmplx(3), cmplx(4)});
    Matrix b(2, 2, {cmplx(2), cmplx(0), cmplx(1), cmplx(2)});
    assert(matrix_near(a * b, Matrix(2, 2, {cmplx(4), cmplx(4), cmplx(10), cmplx(8)})));

    Matrix r32(3, 2, {cmplx(7), cmplx(8), cmplx(9), cmplx(10), cmplx(11), cmplx(12)});
    assert(matrix_near(r23 * r32, Matrix(2, 2, {cmplx(58), cmplx(64), cmplx(139), cmplx(154)})));

    Matrix cm1(1, 2, {cmplx(1, 1), cmplx(0, 2)});
    Matrix cm2(2, 1, {cmplx(2, -1), cmplx(3)});
    assert(matrix_near(cm1 * cm2, Matrix(1, 1, {cmplx(3, 7)})));

    threw = false;
    try { (void)(a * r32); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // operator/ (square, rectangular, error cases)
    Matrix ab = a * b;
    assert(matrix_near(ab / b, a));

    Matrix d3(3, 3, {
        cmplx(2), cmplx(0), cmplx(0),
        cmplx(0), cmplx(1), cmplx(0),
        cmplx(0), cmplx(0), cmplx(4)
    });
    assert(matrix_near(r23 / d3, r23 * d3.inverse()));

    threw = false;
    try { (void)(a / r32); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    threw = false;
    try { (void)(a / r23); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    Matrix singular(2, 2, {cmplx(1), cmplx(2), cmplx(2), cmplx(4)});
    threw = false;
    try { (void)(a / singular); } catch (const std::runtime_error&) { threw = true; }
    assert(threw);

    // operator*= and operator/=
    Matrix sq = a;
    sq *= b;
    assert(matrix_near(sq, ab));
    sq /= b;
    assert(matrix_near(sq, a));

    Matrix rect_mul = r23;
    rect_mul *= r32;
    assert(rect_mul.rows() == 2 && rect_mul.columns() == 2);
    assert(matrix_near(rect_mul, r23 * r32));

    // transpose() (plain transpose, not conjugate transpose)
    assert(matrix_near(a.transpose(), Matrix(2, 2, {cmplx(1), cmplx(3), cmplx(2), cmplx(4)})));
    assert(matrix_near(r23.transpose(), Matrix(3, 2, {cmplx(1), cmplx(4), cmplx(2), cmplx(5), cmplx(3), cmplx(6)})));
    assert(matrix_near(Matrix(1, 1, {cmplx(9)}).transpose(), Matrix(1, 1, {cmplx(9)})));
    assert(matrix_near(m.transpose(), Matrix(2, 2, {cmplx(1, 1), cmplx(3), cmplx(2), cmplx(4, -1)})));

    // determinant() (1x1, 2x2, 3x3, 4x4, complex, singular, non-square)
    assert(cmplx_near(Matrix(1, 1, {cmplx(7, -2)}).determinant(), cmplx(7, -2)));
    assert(cmplx_near(a.determinant(), cmplx(-2.0)));

    Matrix m3(3, 3, {
        cmplx(6), cmplx(1), cmplx(1),
        cmplx(4), cmplx(-2), cmplx(5),
        cmplx(2), cmplx(8), cmplx(7)
    });
    assert(cmplx_near(m3.determinant(), cmplx(-306.0)));

    Matrix m4(4, 4, {
        cmplx(1), cmplx(0), cmplx(2), cmplx(-1),
        cmplx(3), cmplx(0), cmplx(0), cmplx(5),
        cmplx(2), cmplx(1), cmplx(4), cmplx(-3),
        cmplx(1), cmplx(0), cmplx(5), cmplx(0)
    });
    assert(cmplx_near(m4.determinant(), cmplx(30.0)));

    assert(cmplx_near(m.determinant(), cmplx(-1.0, 3.0)));
    assert(cmplx_near(singular.determinant(), cmplx(0.0)));

    threw = false;
    try { (void)r23.determinant(); } catch (const std::logic_error&) { threw = true; }
    assert(threw);

    std::cout << "Youssef (Matrix core, transpose & determinant) tests passed!\n";
    return 0;
}
