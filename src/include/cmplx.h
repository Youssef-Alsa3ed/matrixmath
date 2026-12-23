#include <cmath>


class cmplx {

private:
    double re;
    double im;

public:
    cmplx(double r = 0.0, double i = 0.0) : re(r), im(i) {}

    double real() const { return re; }
    double imag() const { return im; }

    cmplx operator+(const cmplx& other) const {
        return cmplx(re + other.re, im + other.im);
    }

    cmplx operator-(const cmplx& other) const {
        return cmplx(re - other.re, im - other.im);
    }

    cmplx operator*(const cmplx& other) const {
        return cmplx(re * other.re - im * other.im, re * other.im + im * other.re);
    }

    cmplx operator/(const cmplx& other) const {
        double denom = other.re * other.re + other.im * other.im;
        return cmplx((re * other.re + im * other.im) / denom,
                     (im * other.re - re * other.im) / denom);
    }

    cmplx& operator*=(const cmplx& other) {
        double new_re = re * other.re - im * other.im;
        double new_im = re * other.im + im * other.re;
        re = new_re;
        im = new_im;
        return *this;
    }

    cmplx& operator/=(const cmplx& other) {
        double denom = other.re * other.re + other.im * other.im;
        double new_re = (re * other.re + im * other.im) / denom;
        double new_im = (im * other.re - re * other.im) / denom;
        re = new_re;
        im = new_im;
        return *this;
    }

    cmplx& operator+=(const cmplx& other) {
        re += other.re;
        im += other.im;
        return *this;
    }

    cmplx& operator-=(const cmplx& other) {
        re -= other.re;
        im -= other.im;
        return *this;
    }

    cmplx operator-() const {
        return cmplx(-re, -im);
    }
    friend std::ostream& operator<<(std::ostream& os, const cmplx& c) {
        os << c.re << " + " << c.im << "i";
        return os;
    }

    double abs(){
        return std::sqrt(re * re + im * im);
    }


};