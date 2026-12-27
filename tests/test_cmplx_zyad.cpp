// Owner: Zyad Mohamed Mostafa (cmplx class)
// Tests: cmplx constructors, real, imag, +, -, *, /, +=, -=, *=, /=, unary -, abs, <<
// Compile & run:
//   g++ tests/test_cmplx_zyad.cpp src/cmplx.cpp -o build/test_cmplx && ./build/test_cmplx

#include "../src/include/cmplx.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

static bool near(double a, double b, double tol = 1e-9) {
    return std::fabs(a - b) < tol;
}

static bool cmplx_near(const cmplx& a, const cmplx& b, double tol = 1e-9) {
    return near(a.real(), b.real(), tol) && near(a.imag(), b.imag(), tol);
}

static std::string to_str(const cmplx& c) {
    std::ostringstream oss;
    oss << c;
    return oss.str();
}

int main() {
    // Constructors, real(), imag()
    cmplx def;
    assert(near(def.real(), 0.0) && near(def.imag(), 0.0));

    cmplx only_re(5.5);
    assert(near(only_re.real(), 5.5) && near(only_re.imag(), 0.0));

    cmplx a(3.0, 4.0);
    cmplx b(1.0, -2.0);
    assert(near(a.real(), 3.0) && near(a.imag(), 4.0));

    // Binary arithmetic: +, -, *, /
    assert(cmplx_near(a + b, cmplx(4.0, 2.0)));
    assert(cmplx_near(a - b, cmplx(2.0, 6.0)));
    assert(cmplx_near(a * b, cmplx(11.0, -2.0)));
    assert(cmplx_near(a / b, cmplx(-1.0, 2.0)));

    // Compound assignment: +=, -=, *=, /=
    cmplx c(3.0, 4.0);
    c += b;
    assert(cmplx_near(c, cmplx(4.0, 2.0)));
    c -= b;
    assert(cmplx_near(c, cmplx(3.0, 4.0)));
    c *= b;
    assert(cmplx_near(c, cmplx(11.0, -2.0)));
    c /= b;
    assert(cmplx_near(c, cmplx(3.0, 4.0)));

    // Self compound operations
    cmplx s(2.0, 3.0);
    s *= s;
    assert(cmplx_near(s, cmplx(-5.0, 12.0)));
    s /= s;
    assert(cmplx_near(s, cmplx(1.0, 0.0)));

    // Unary negation
    assert(cmplx_near(-a, cmplx(-3.0, -4.0)));
    assert(cmplx_near(-def, cmplx(0.0, 0.0)));

    // abs()
    assert(near(def.abs(), 0.0));
    assert(near(a.abs(), 5.0));
    assert(near(cmplx(0.0, -7.0).abs(), 7.0));

    // operator<< formatting and near-zero epsilon clamping
    assert(to_str(cmplx(0.0, 0.0)) == "0");
    assert(to_str(cmplx(3.0, 0.0)) == "3");
    assert(to_str(cmplx(-2.5, 0.0)) == "-2.5");
    assert(to_str(cmplx(0.0, 1.0)) == "i");
    assert(to_str(cmplx(0.0, -1.0)) == "-i");
    assert(to_str(cmplx(0.0, 4.0)) == "4i");
    assert(to_str(cmplx(0.0, -4.0)) == "-4i");
    assert(to_str(cmplx(2.0, 1.0)) == "2+i");
    assert(to_str(cmplx(2.0, -1.0)) == "2-i");
    assert(to_str(cmplx(2.0, 3.0)) == "2+3i");
    assert(to_str(cmplx(2.0, -3.0)) == "2-3i");
    assert(to_str(cmplx(1e-13, 0.0)) == "0");
    assert(to_str(cmplx(5.0, -1e-13)) == "5");
    assert(to_str(cmplx(1e-13, 1.0)) == "i");

    std::cout << "Zyad (cmplx) tests passed!\n";
    return 0;
}
