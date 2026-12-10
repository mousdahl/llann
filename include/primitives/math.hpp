// Math functions for llann library

#include <stdexcept>

#include "vector.hpp"
#include "matrix.hpp"

namespace llann {
    inline double dot(const vector& a, const vector& b) {
        if (a.size() != b.size()) {
            throw std::invalid_argument("Vectors must be of the same size for dot product");
        }

        double result = 0.0;
        for (int i = 0; i < a.size(); ++i) {
            result += a[i] * b[i];
        }
        return result;
    }

    inline matrix multiply(const matrix& A, const matrix& B) {
        if (A.cols() != B.rows()) {
            throw std::invalid_argument("Matrix A's columns must match Matrix B's rows for multiplication");
        }

        matrix C(A.rows(), B.cols());
        for (int i = 0; i < A.rows(); ++i) {
            for (int j = 0; j < B.cols(); ++j) {
                C.data()[i * B.cols() + j] = 0.0;
                for (int k = 0; k < A.cols(); ++k) {
                    C.data()[i * B.cols() + j] += A.data()[i * A.cols() + k] * B.data()[k * B.cols() + j];
                }
            }
        }
        return C;
    }
} // namespace llann    