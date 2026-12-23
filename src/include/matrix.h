#ifndef MATRIXLIB_MATRIX_H
#define MATRIXLIB_MATRIX_H

#include <array>
#include <cstddef>

namespace matrixlib {

template <std::size_t N, std::size_t M>
class Matrix {
public:

    template <std::size_t, std::size_t>
    friend class Matrix;

    using size_type = std::size_t;

    static constexpr size_type rows = N;
    static constexpr size_type columns = M;

    Matrix() = delete;

    Matrix(const std::array<cmplx, N * M>& data) : data_(data) {}

    constexpr cmplx& operator()(size_type row, size_type column) noexcept {
        return data_[row * M + column];
    }

    constexpr const cmplx& operator()(size_type row, size_type column) const noexcept {
        return data_[row * M + column];
    }

    constexpr cmplx& at(size_type row, size_type column) {
        return data_.at(row * M + column);
    }

    constexpr const cmplx& at(size_type row, size_type column) const {
        return data_.at(row * M + column);
    }

    static constexpr size_type size() noexcept { return N * M; }

    friend std::ostream& operator<<(std::ostream& os, const Matrix<N, M>& matrix) {
        for (size_type i = 0; i < N; ++i) {
            os << "| ";
            for (size_type j = 0; j < M; ++j) {
                os << matrix(i, j) << " ";
            }
            os << "|\n";
        }
        return os;
    }


    Matrix operator+(const Matrix<N, M>& other) const {
        std::array<cmplx, N * M> result_data{};
        for (size_type i = 0; i < N * M; ++i) {
            result_data[i] = data_[i] + other.data_[i];
        }
        return Matrix<N, M>(result_data);
    }

    Matrix operator-(const Matrix<N, M>& other) const {
        std::array<cmplx, N * M> result_data{};
        for (size_type i = 0; i < N * M; ++i) {
            result_data[i] = data_[i] - other.data_[i];
        }
        return Matrix<N, M>(result_data);
    }

    template <std::size_t P, std::size_t Q>
    Matrix<N, Q> operator*(const Matrix<P, Q>& other) const {
        static_assert(M == P, "Matrix multiplication requires compatible dimensions.");

        std::array<cmplx, N * Q> result_data{};

        for (size_type i = 0; i < N; ++i) {
            for (size_type j = 0; j < Q; ++j) {
                cmplx sum{};
                for (size_type k = 0; k < M; ++k) {
                    sum += data_[i * M + k] * other.data_[k * Q + j];
                }
                result_data[i * Q + j] = sum;
            }
        }
        return Matrix<N, Q>(result_data);
    }


    template <std::size_t P, std::size_t Q>
    Matrix<N, Q>& operator/(const Matrix<P, Q>& other) {
        static_assert(M == P, "Matrix division requires compatible dimensions.");
        static_assert(P == Q, "Matrix division requires the divisor to be square.");
        Matrix<P, Q> other_inverse = other.inverse();
        return (*this) *= other_inverse;
    }


    template <std::size_t P, std::size_t Q>
    Matrix<N, Q>& operator*=(const Matrix<P, Q>& other) {  

        static_assert(M == P, "Matrix multiplication requires compatible dimensions.");

        std::array<cmplx, N * Q> result_data{};

        for (size_type i = 0; i < N; ++i) {
            for (size_type j = 0; j < Q; ++j) {
                cmplx sum{};
                for (size_type k = 0; k < M; ++k) {
                    sum += data_[i * M + k] * other.data_[k * Q + j];
                }
                result_data[i * Q + j] = sum;
            }
        }

        data_ = result_data;
        return *this;
    }

    Matrix<M, N> transpose() const {
        std::array<cmplx, N * M> result{};

        for (size_type i = 0; i < N; ++i) {
            for (size_type j = 0; j < M; ++j) {
                result[j * N + i] = data_[i * M + j];
            }
        }

        return Matrix<M, N>(result);
    }


    cmplx determinant() const {
        static_assert(N == M);


        if constexpr (N == 1) {
            return data_[0];
        }
        else if constexpr (N == 2) {
            return data_[0] * data_[3] - data_[1] * data_[2];
        }
        else {
            cmplx result{};

            for (size_type j = 0; j < N; ++j) {
                std::array<cmplx, (N - 1) * (N - 1)> minor{};

                size_type index = 0;

                for (size_type row = 1; row < N; ++row) {
                    for (size_type col = 0; col < N; ++col) {
                        if (col == j)
                            continue;

                        minor[index++] = data_[row * N + col];
                    }
                }

                Matrix<N - 1, N - 1> submatrix(minor);

                cmplx cofactor = submatrix.determinant();

                if (j % 2 != 0)
                    cofactor = -cofactor;

                result += data_[j] * cofactor;
            }

            return result;
        }
    }


    Matrix<N, M> inverse() const{
        static_assert(N == M);

        std::array<std::array<cmplx, 2 * N>, N> augmented{};

        // Construct [A | I]
        double scale = 0.0;

        for (size_type i = 0; i < N; ++i) {
            for (size_type j = 0; j < N; ++j) {
                augmented[i][j] = data_[i * N + j];
                augmented[i][j + N] = (i == j) ? cmplx{1.0, 0.0} : cmplx{0.0, 0.0};

                scale = std::max(scale, augmented[i][j].abs());
            }
        }

        if (scale == 0.0)
            throw std::runtime_error("Matrix is singular.");

        const double epsilon =
            std::numeric_limits<double>::epsilon() * scale * N;

        // Gauss-Jordan elimination
        for (size_type k = 0; k < N; ++k) {

            // 1. Find pivot row
            size_type pivot_row = k;

            for (size_type i = k + 1; i < N; ++i) {
                if (augmented[i][k].abs() >
                    augmented[pivot_row][k].abs()) {
                    pivot_row = i;
                }
            }

            // 2. Check for singularity
            if (augmented[pivot_row][k].abs() <= epsilon)
                throw std::runtime_error("Matrix is singular or ill-conditioned.");

            // 3. Swap rows
            std::swap(augmented[k], augmented[pivot_row]);

            // 4. Normalize pivot row
            cmplx pivot = augmented[k][k];

            for (size_type j = 0; j < 2 * N; ++j) {
                augmented[k][j] /= pivot;
            }

            // 5. Eliminate other rows
            for (size_type i = 0; i < N; ++i) {
                if (i == k)
                    continue;

                cmplx factor = augmented[i][k];

                for (size_type j = 0; j < 2 * N; ++j) {
                    augmented[i][j] -= factor * augmented[k][j];
                }

                augmented[i][k] = cmplx{};
            }
        }

        // 6. Extract inverse
        std::array<cmplx, N * N> result{};

        for (size_type i = 0; i < N; ++i) {
            for (size_type j = 0; j < N; ++j) {
                result[i * N + j] = augmented[i][j + N];
            }
        }

        return Matrix<N, N>(result);
    }


private:
    std::array<cmplx, N * M> data_{};
};

} 

#endif 
