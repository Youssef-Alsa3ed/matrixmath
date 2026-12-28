// Owner: Amr Ahmed Ghoniem (main CLI function in src/main.cpp)
// Tests: main() end-to-end CLI flow for +, -, *, /, ^, T, D, I, and error paths
// Compile & run:
//   g++ tests/test_main_amr.cpp src/matrix.cpp src/cmplx.cpp -o build/test_main && ./build/test_main

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include "../src/include/cmplx.h"
#include "../src/include/matrix.h"


// hack to omit the main function from the src/main.cpp
#define main matrixmath_main
#include "../src/main.cpp"
#undef main

static std::string run_main(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;

    std::streambuf* old_in = std::cin.rdbuf(in.rdbuf());
    std::streambuf* old_out = std::cout.rdbuf(out.rdbuf());
    std::cin.clear();

    int rc = matrixmath_main();
    assert(rc == 0);

    std::cin.rdbuf(old_in);
    std::cout.rdbuf(old_out);
    std::cin.clear();

    return out.str();
}

int main() {
    // Binary operations
    assert(run_main("[1+i 2; 3 4-i]\n+\n[2 1; -1 i]\n") == "[3+i 3;2 4]\n");
    assert(run_main("[5 3; 2 1]\n-\n[1 2; 3 4]\n") == "[4 1;-1 -3]\n");
    assert(run_main("[1 2; 3 4]\n*\n[2 0; 1 2]\n") == "[4 4;10 8]\n");
    assert(run_main("[4 4; 10 8]\n/\n[2 0; 1 2]\n") == "[1 2;3 4]\n");

    // Power operation
    assert(run_main("[1 2; 3 4]\n^\n3\n") == "[37 54;81 118]\n");
    assert(run_main("[1 2; 3 4]\n^\n0\n") == "[1 0;0 1]\n");
    assert(run_main("[4 7; 2 6]\n^\n-1\n") == "[0.6 -0.7;-0.2 0.4]\n");

    // Unary operations (including whitespace around operator)
    assert(run_main("[1 2 3; 4 5 6]\n  T  \n") == "[1 4;2 5;3 6]\n");
    assert(run_main("[1 2; 3 4]\nD\n") == "-2\n");
    assert(run_main("[1 2; 3 4]\nI\n") == "[-2 1;1.5 -0.5]\n");

    // Error paths
    assert(run_main("") == "ERROR\n");                              // empty input
    assert(run_main("bad matrix\nT\n") == "ERROR\n");               // invalid first matrix
    assert(run_main("[1 2; 3 4]") == "ERROR\n");                    // missing operator line
    assert(run_main("[1 2; 3 4]\n?\n") == "ERROR\n");               // unknown operator
    assert(run_main("[1 2; 3 4]\n+\n") == "ERROR\n");               // missing second matrix
    assert(run_main("[1 2; 3 4]\n+\nbad\n") == "ERROR\n");          // invalid second matrix
    assert(run_main("[1 2; 3 4]\n^\n") == "ERROR\n");               // missing exponent
    assert(run_main("[1 2; 3 4]\n^\n2.5\n") == "ERROR\n");          // invalid exponent
    assert(run_main("[1 2; 3 4]\n+\n[1 2 3]\n") == "ERROR\n");      // dimension mismatch
    assert(run_main("[1 2; 2 4]\nI\n") == "ERROR\n");               // singular inverse
    assert(run_main("[1 2 3; 4 5 6]\nD\n") == "ERROR\n");           // non-square determinant

    std::cout << "Amr (main CLI) tests passed!\n";
    return 0;
}
