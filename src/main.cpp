#include <iostream>
#include <sstream>
#include <string>
#include "include/cmplx.h"
#include "include/matrix.h"


using namespace std;
using namespace matrixlib;

bool parse_double(const std::string& s, double& out) {
    if (s.empty()) {
        return false;
    }
    try {
        std::size_t pos = 0;
        out = std::stod(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

bool parse_imag(const std::string& s, double& out) {
    if (s.empty() || s == "+") {
        out = 1.0;
        return true;
    }
    if (s == "-") {
        out = -1.0;
        return true;
    }
    return parse_double(s, out);
}

cmplx parse_element(const std::string& element, int& success) {
    std::size_t i_pos = element.find('i');

    if (i_pos == std::string::npos) {
        double real = 0.0;
        if (!parse_double(element, real)) {
            success = 0;
            return cmplx{};
        }
        return cmplx(real, 0.0);
    }

    if (i_pos != element.size() - 1) {
        success = 0;
        return cmplx{};
    }

    std::string body = element.substr(0, i_pos);
    std::size_t split_pos = body.find_first_of("+-", 1);

    if (split_pos == std::string::npos) {
        double imag = 0.0;
        if (!parse_imag(body, imag)) {
            success = 0;
            return cmplx{};
        }
        return cmplx(0.0, imag);
    }

    double real = 0.0;
    double imag = 0.0;
    if (!parse_double(body.substr(0, split_pos), real) ||
        !parse_imag(body.substr(split_pos), imag)) {
        success = 0;
        return cmplx{};
    }

    return cmplx(real, imag);
}

std::string trim(const std::string& s) {
    std::size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    std::size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool parse_int(const std::string& s, int& out) {
    if (s.empty()) {
        return false;
    }
    try {
        std::size_t pos = 0;
        out = std::stoi(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

Matrix parse_input(const std::string& input, int& success) {
    string trimmed_input = trim(input);
    if (trimmed_input.size() < 2 || trimmed_input.front() != '[' || trimmed_input.back() != ']') {
        success = 0;
        return Matrix(1, 1);
    }

    trimmed_input.erase(0, 1); // remove first '['
    trimmed_input.pop_back();  // remove last ']'

    if (trimmed_input.empty() || trimmed_input.back() == ';') {
        success = 0;
        return Matrix(1, 1);
    }

    int rows = 0;
    int columns = -1;
    vector<cmplx> data;

    stringstream ss(trimmed_input);
    string row;

    // ';' as delimiter for rows
    while (getline(ss, row, ';')) {
        rows++;

        stringstream row_ss(row);
        string element;
        int current_columns = 0;
        // whitespace as delimiter for elements in a row
        while (row_ss >> element) {
            current_columns++;
            cmplx value = parse_element(element, success);
            if (!success) {
                return Matrix(1, 1);
            }
            data.push_back(value);
        }

        if (current_columns == 0) {
            success = 0;
            return Matrix(1, 1);
        }

        if (columns == -1) {
            columns = current_columns;
        } else if (current_columns != columns) {
            success = 0;
            return Matrix(1, 1);
        }
    }

    if (rows == 0 || columns <= 0) {
        success = 0;
        return Matrix(1, 1);
    }

    return Matrix(rows, columns, data);
}

int main() {
    auto fail = []() {
        cout << "ERROR\n";
        return 0;
    };

    string line;
    if (!getline(cin, line)) {
        return fail();
    }

    int success = 1;
    Matrix mat1 = parse_input(line, success);
    if (!success) {
        return fail();
    }

    string op_line;
    if (!getline(cin, op_line)) {
        return fail();
    }
    string op = trim(op_line);

    try {
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            string line2;
            if (!getline(cin, line2)) {
                return fail();
            }
            Matrix mat2 = parse_input(line2, success);
            if (!success) {
                return fail();
            }

            if (op == "+") {
                cout << (mat1 + mat2) << '\n';
            } else if (op == "-") {
                cout << (mat1 - mat2) << '\n';
            } else if (op == "*") {
                cout << (mat1 * mat2) << '\n';
            } else {
                cout << (mat1 / mat2) << '\n';
            }
        } else if (op == "^") {
            string exp_line;
            if (!getline(cin, exp_line)) {
                return fail();
            }
            int exponent = 0;
            if (!parse_int(trim(exp_line), exponent)) {
                return fail();
            }
            cout << mat1.power(exponent) << '\n';
        } else if (op == "T") {
            cout << mat1.transpose() << '\n';
        } else if (op == "D") {
            cout << mat1.determinant() << '\n';
        } else if (op == "I") {
            cout << mat1.inverse() << '\n';
        } else {
            return fail();
        }
    } catch (const std::exception&) {
        return fail();
    }

    return 0;
}