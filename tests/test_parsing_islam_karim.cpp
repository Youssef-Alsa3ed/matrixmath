// Owners: Islam Khaled Ibrahim & Karim Ahmed Hassen (parsing functions in src/main.cpp)
// Tests: trim, parse_double, parse_int, parse_imag, parse_element, parse_input
// Compile & run:
//   g++ tests/test_parsing_islam_karim.cpp src/matrix.cpp src/cmplx.cpp -o build/test_parsing && ./build/test_parsing

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

#include "../src/include/cmplx.h"
#include "../src/include/matrix.h"

#define main matrixmath_main
#include "../src/main.cpp"
#undef main

static bool near(double a, double b, double tol = 1e-9) {
    return std::fabs(a - b) < tol;
}

static bool cmplx_near(const cmplx& a, const cmplx& b, double tol = 1e-9) {
    return near(a.real(), b.real(), tol) && near(a.imag(), b.imag(), tol);
}

int main() {
    // --- trim ---
    assert(trim("  hello  ") == "hello");
    assert(trim("\t\r\n hello world \n\t") == "hello world");
    assert(trim("   \t\n  ") == "");
    assert(trim("") == "");
    assert(trim("clean") == "clean");

    // --- parse_double ---
    double d = 0.0;
    assert(parse_double("42", d) && near(d, 42.0));
    assert(parse_double("-3.5", d) && near(d, -3.5));
    assert(parse_double("+2.25", d) && near(d, 2.25));
    assert(!parse_double("", d));
    assert(!parse_double("12abc", d));
    assert(!parse_double("abc", d));

    // --- parse_int ---
    int k = 0;
    assert(parse_int("0", k) && k == 0);
    assert(parse_int("42", k) && k == 42);
    assert(parse_int("-7", k) && k == -7);
    assert(!parse_int("", k));
    assert(!parse_int("3.5", k));
    assert(!parse_int("abc", k));
    assert(!parse_int("99999999999999999999", k));

    // --- parse_imag ---
    assert(parse_imag("", d) && near(d, 1.0));
    assert(parse_imag("+", d) && near(d, 1.0));
    assert(parse_imag("-", d) && near(d, -1.0));
    assert(parse_imag("5", d) && near(d, 5.0));
    assert(parse_imag("-2.5", d) && near(d, -2.5));
    assert(!parse_imag("abc", d));

    // --- parse_element (reset success = 1 before each call) ---
    int success = 1;
    cmplx c = parse_element("5", success);
    assert(success == 1 && cmplx_near(c, cmplx(5.0, 0.0)));

    success = 1;
    c = parse_element("-3.5", success);
    assert(success == 1 && cmplx_near(c, cmplx(-3.5, 0.0)));

    success = 1;
    c = parse_element("i", success);
    assert(success == 1 && cmplx_near(c, cmplx(0.0, 1.0)));

    success = 1;
    c = parse_element("+i", success);
    assert(success == 1 && cmplx_near(c, cmplx(0.0, 1.0)));

    success = 1;
    c = parse_element("-i", success);
    assert(success == 1 && cmplx_near(c, cmplx(0.0, -1.0)));

    success = 1;
    c = parse_element("4i", success);
    assert(success == 1 && cmplx_near(c, cmplx(0.0, 4.0)));

    success = 1;
    c = parse_element("-2.5i", success);
    assert(success == 1 && cmplx_near(c, cmplx(0.0, -2.5)));

    success = 1;
    c = parse_element("1+i", success);
    assert(success == 1 && cmplx_near(c, cmplx(1.0, 1.0)));

    success = 1;
    c = parse_element("1-i", success);
    assert(success == 1 && cmplx_near(c, cmplx(1.0, -1.0)));

    success = 1;
    c = parse_element("-3+2i", success);
    assert(success == 1 && cmplx_near(c, cmplx(-3.0, 2.0)));

    success = 1;
    c = parse_element("-3-4.5i", success);
    assert(success == 1 && cmplx_near(c, cmplx(-3.0, -4.5)));

    const char* bad_elements[] = {"i+1", "1+2ii", "abc", "1+abci", "abc+2i", ""};
    for (const char* bad : bad_elements) {
        success = 1;
        (void)parse_element(bad, success);
        assert(success == 0);
    }

    // --- parse_input (reset success = 1 before each call) ---
    success = 1;
    Matrix m22 = parse_input("[1+i 2; 3 4-i]", success);
    assert(success == 1 && m22.rows() == 2 && m22.columns() == 2);
    assert(cmplx_near(m22.at(0, 0), cmplx(1, 1)));
    assert(cmplx_near(m22.at(0, 1), cmplx(2, 0)));
    assert(cmplx_near(m22.at(1, 0), cmplx(3, 0)));
    assert(cmplx_near(m22.at(1, 1), cmplx(4, -1)));

    success = 1;
    Matrix m11 = parse_input("  [  -i  ]  ", success);
    assert(success == 1 && m11.rows() == 1 && m11.columns() == 1);
    assert(cmplx_near(m11.at(0, 0), cmplx(0, -1)));

    success = 1;
    Matrix m13 = parse_input("[1  2   3]", success);
    assert(success == 1 && m13.rows() == 1 && m13.columns() == 3);

    success = 1;
    Matrix m31 = parse_input("[1; 2; 3]", success);
    assert(success == 1 && m31.rows() == 3 && m31.columns() == 1);

    const char* bad_matrices[] = {
        "",
        "1 2; 3 4",
        "[1 2; 3 4",
        "[]",
        "[1 2;]",
        "[1 2; ; 3 4]",
        "[1 2; 3]",
        "[1 abc; 3 4]"
    };
    for (const char* bad : bad_matrices) {
        success = 1;
        (void)parse_input(bad, success);
        assert(success == 0);
    }

    std::cout << "Islam & Karim (parsing) tests passed!\n";
    return 0;
}
