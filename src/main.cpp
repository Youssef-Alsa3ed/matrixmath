#include <iostream>
#include "include/cmplx.h"
#include "include/matrix.h"


using namespace std;
using namespace matrixlib;
int main(){

    cmplx c1(1.0, 2.0);
    cmplx c2(3.0, 4.0);
    cout << c1 << endl;
    cout << c2 << endl;

    cout << "Real part: " << c1.real() << endl;
    cout << "Imaginary part: " << c1.imag() << endl;
    cout << "Real part: " << c2.real() << endl;
    cout << "Imaginary part: " << c2.imag() << endl;

    cout << "Addition: " << c1 + c2 << endl;
    cout << "Subtraction: " << c1 - c2 << endl;
    cout << "Multiplication: " << c1 * c2 << endl;
    cout << "Division: " << c1 / c2 << endl;   
    
    Matrix<2, 2> mat({c1, c2, c2, c1});
    cout << "Matrix:\n" << mat << endl;

    Matrix<2, 3> mat2({c2, c1, c1, c2, c1, c2});
    cout << "Matrix:\n" << mat2 << endl;

    cout << "Matrix Addition:\n" << mat + mat << endl;
    cout << "Matrix Subtraction:\n" << mat - mat << endl;
    cout << "Matrix Multiplication:\n" << mat * mat2 << endl;
    cout << "Matrix Transpose:\n" << "original\n" << mat << "\ntransposed\n" << mat.transpose() << endl;
    cout << "Matrix Determinant:\n" << mat.determinant() << endl;
    cout << "Matrix Inverse:\n" << mat.inverse() << endl;
    cout << "Matrix Division:\n" << mat / mat << endl;
    return 0;
}