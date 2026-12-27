#ifndef MATRIXLIB_CMPLX_H
#define MATRIXLIB_CMPLX_H

#include <ostream>

class cmplx {
private:
    double re;
    double im;

public:
    cmplx(double r = 0.0, double i = 0.0);

    double real() const;
    double imag() const;

    cmplx operator+(const cmplx& other) const;
    cmplx operator-(const cmplx& other) const;
    cmplx operator*(const cmplx& other) const;
    cmplx operator/(const cmplx& other) const;

    cmplx& operator*=(const cmplx& other);
    cmplx& operator/=(const cmplx& other);
    cmplx& operator+=(const cmplx& other);
    cmplx& operator-=(const cmplx& other);

    cmplx operator-() const;

    friend std::ostream& operator<<(std::ostream& os, const cmplx& c);

    double abs() const;
};

#endif
