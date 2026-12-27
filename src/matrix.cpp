#include "include/matrix.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace matrixlib {

Matrix::Matrix(int rows, int columns)
    : rows_(rows), columns_(columns), data_(rows > 0 && columns > 0 ? static_cast<std::size_t>(rows) * columns : 0) {
    if (rows <= 0 || columns <= 0) {
        throw std::invalid_argument("Matrix dimensions must be greater than zero.");
    }
}

Matrix::Matrix(int rows, int columns, std::vector<cmplx> data)
    : rows_(rows), columns_(columns), data_(std::move(data)) {
    if (rows <= 0 || columns <= 0) {
        throw std::invalid_argument("Matrix dimensions must be greater than zero.");
    }
    if (static_cast<int>(data_.size()) != rows * columns) {
        throw std::invalid_argument("Data size does not match matrix dimensions.");
    }
}

int Matrix::rows() const  {
    return rows_;
}

int Matrix::columns() const  {
    return columns_;
}

int Matrix::size() const  {
    return data_.size();
}


const cmplx& Matrix::at(int row, int column) const {
    if (row < 0 || row >= rows_ || column < 0 || column >= columns_) {
        throw std::out_of_range("Matrix index out of range.");
    }
    return data_[row * columns_ + column];
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    os << '[';
    for (int i = 0; i < matrix.rows_; ++i) {
        if (i > 0) {
            os << ';';
        }
        for (int j = 0; j < matrix.columns_; ++j) {
            if (j > 0) {
                os << ' ';
            }
            os << matrix.at(i, j);
        }
    }
    os << ']';
    return os;
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows_ != other.rows_ || columns_ != other.columns_) {
        throw std::invalid_argument("Matrix addition requires matching dimensions.");
    }

    std::vector<cmplx> result_data(data_.size());
    for (std::size_t i = 0; i < data_.size(); ++i) {
        result_data[i] = data_[i] + other.data_[i];
    }
    return Matrix(rows_, columns_, std::move(result_data));
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows_ != other.rows_ || columns_ != other.columns_) {
        throw std::invalid_argument("Matrix subtraction requires matching dimensions.");
    }

    std::vector<cmplx> result_data(data_.size());
    for (std::size_t i = 0; i < data_.size(); ++i) {
        result_data[i] = data_[i] - other.data_[i];
    }
    return Matrix(rows_, columns_, std::move(result_data));
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (columns_ != other.rows_) {
        throw std::invalid_argument("Matrix multiplication requires compatible dimensions.");
    }

    std::vector<cmplx> result_data(rows_ * other.columns_);
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < other.columns_; ++j) {
            cmplx sum{};
            for (int k = 0; k < columns_; ++k) {
                sum += data_[i * columns_ + k] * other.data_[k * other.columns_ + j];
            }
            result_data[i * other.columns_ + j] = sum;
        }
    }
    return Matrix(rows_, other.columns_, std::move(result_data));
}

Matrix Matrix::operator/(const Matrix& other) const {
    if (columns_ != other.rows_) {
        throw std::invalid_argument("Matrix division requires compatible dimensions.");
    }
    if (other.rows_ != other.columns_) {
        throw std::invalid_argument("Matrix division requires the divisor to be square.");
    }
    return (*this) * other.inverse();
}

Matrix& Matrix::operator*=(const Matrix& other) {
    *this = (*this) * other;
    return *this;
}

Matrix& Matrix::operator/=(const Matrix& other) {
    *this = (*this) / other;
    return *this;
}

Matrix Matrix::transpose() const {
    std::vector<cmplx> result(data_.size());
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < columns_; ++j) {
            result[j * rows_ + i] = data_[i * columns_ + j];
        }
    }
    return Matrix(columns_, rows_, std::move(result));
}

cmplx Matrix::determinant() const {
    if (rows_ != columns_) {
        throw std::invalid_argument("Determinant requires a square matrix.");
    }

    if (rows_ == 1) {
        return data_[0];
    }
    if (rows_ == 2) {
        return data_[0] * data_[3] - data_[1] * data_[2];
    }

    cmplx result{};
    const int sub_n = rows_ - 1;

    for (int j = 0; j < rows_; ++j) {
        std::vector<cmplx> minor(sub_n * sub_n);
        int index = 0;

        for (int row = 1; row < rows_; ++row) {
            for (int col = 0; col < rows_; ++col) {
                if (col == j) {
                    continue;
                }
                minor[index++] = data_[row * rows_ + col];
            }
        }

        Matrix submatrix(sub_n, sub_n, std::move(minor));
        cmplx cofactor = submatrix.determinant();

        if (j % 2 != 0) {
            cofactor = -cofactor;
        }
        result += data_[j] * cofactor;
    }

    return result;
}

Matrix Matrix::inverse() const {
    if (rows_ != columns_) {
        throw std::invalid_argument("Inverse requires a square matrix.");
    }

    const int n = rows_;
    std::vector<std::vector<cmplx>> augmented(n, std::vector<cmplx>(2 * n));

    // [A | I]
    double scale = 0.0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            augmented[i][j] = data_[i * n + j];
            augmented[i][j + n] = (i == j) ? cmplx{1.0, 0.0} : cmplx{0.0, 0.0};
            scale = std::max(scale, augmented[i][j].abs());
        }
    }

    if (scale == 0.0) {
        throw std::runtime_error("Matrix is singular.");
    }

    const double epsilon = std::numeric_limits<double>::epsilon() * scale * n;

    for (int k = 0; k < n; ++k) {
        int pivot_row = k;
        for (int i = k + 1; i < n; ++i) {
            if (augmented[i][k].abs() > augmented[pivot_row][k].abs()) {
                pivot_row = i;
            }
        }

        if (augmented[pivot_row][k].abs() <= epsilon) {
            throw std::runtime_error("Matrix is singular or ill-conditioned.");
        }

        std::swap(augmented[k], augmented[pivot_row]);

        cmplx pivot = augmented[k][k];
        for (int j = 0; j < 2 * n; ++j) {
            augmented[k][j] /= pivot;
        }

        for (int i = 0; i < n; ++i) {
            if (i == k) {
                continue;
            }
            cmplx factor = augmented[i][k];
            for (int j = 0; j < 2 * n; ++j) {
                augmented[i][j] -= factor * augmented[k][j];
            }
            augmented[i][k] = cmplx{};
        }
    }

    std::vector<cmplx> result(n * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            result[i * n + j] = augmented[i][j + n];
        }
    }

    return Matrix(n, n, std::move(result));
}

Matrix Matrix::power(int exponent) const {
    if (rows_ != columns_) {
        throw std::invalid_argument("Power requires a square matrix.");
    }

    const int n = rows_;
    std::vector<cmplx> id_data(static_cast<std::size_t>(n) * n, cmplx{0.0, 0.0});
    for (int i = 0; i < n; ++i) {
        id_data[i * n + i] = cmplx{1.0, 0.0};
    }
    Matrix result(n, n, std::move(id_data));

    if (exponent == 0) {
        return result;
    }

    Matrix base = (exponent < 0) ? inverse() : *this;
    long long exp = (exponent < 0) ? -static_cast<long long>(exponent) : static_cast<long long>(exponent);

    while (exp > 0) {
        if (exp & 1) {
            result *= base;
        }
        exp >>= 1;
        if (exp > 0) {
            base *= base;
        }
    }

    return result;
}

} // namespace matrixlib
