#include "include/cmplx.h"

#include <cmath>

cmplx::cmplx(double r, double i) : re(r), im(i) {}

double cmplx::real() const {
    return re;
}

double cmplx::imag() const {
    return im;
}

cmplx cmplx::operator+(const cmplx& other) const {
    return cmplx(re + other.re, im + other.im);
}

cmplx cmplx::operator-(const cmplx& other) const {
    return cmplx(re - other.re, im - other.im);
}

cmplx cmplx::operator*(const cmplx& other) const {
    return cmplx(re * other.re - im * other.im, re * other.im + im * other.re);
}

cmplx cmplx::operator/(const cmplx& other) const {
    double denom = other.re * other.re + other.im * other.im;
    return cmplx((re * other.re + im * other.im) / denom,
                 (im * other.re - re * other.im) / denom);
}

cmplx& cmplx::operator*=(const cmplx& other) {
    double new_re = re * other.re - im * other.im;
    double new_im = re * other.im + im * other.re;
    re = new_re;
    im = new_im;
    return *this;
}

cmplx& cmplx::operator/=(const cmplx& other) {
    double denom = other.re * other.re + other.im * other.im;
    double new_re = (re * other.re + im * other.im) / denom;
    double new_im = (im * other.re - re * other.im) / denom;
    re = new_re;
    im = new_im;
    return *this;
}

cmplx& cmplx::operator+=(const cmplx& other) {
    re += other.re;
    im += other.im;
    return *this;
}

cmplx& cmplx::operator-=(const cmplx& other) {
    re -= other.re;
    im -= other.im;
    return *this;
}

cmplx cmplx::operator-() const {
    return cmplx(-re, -im);
}

std::ostream& operator<<(std::ostream& os, const cmplx& c) {
    constexpr double eps = 1e-12;
    double r = (std::abs(c.re) < eps) ? 0.0 : c.re;
    double i = (std::abs(c.im) < eps) ? 0.0 : c.im;

    if (i == 0.0) {
        os << r;
        return os;
    }

    if (r == 0.0) {
        if (i == 1.0) {
            os << "i";
        } else if (i == -1.0) {
            os << "-i";
        } else {
            os << i << "i";
        }
        return os;
    }

    os << r;
    if (i > 0.0) {
        os << "+";
        if (i != 1.0) {
            os << i;
        }
        os << "i";
    } else {
        os << "-";
        if (i != -1.0) {
            os << -i;
        }
        os << "i";
    }
    return os;
}

double cmplx::abs() const {
    return std::sqrt(re * re + im * im);
}
