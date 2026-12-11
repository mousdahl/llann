// Math functions for llann library

#include <stdexcept>

#include "matrix.hpp"
#include "vector.hpp"

namespace llann {

// Computes the dot product of two vectors
// The scalar result of the dot product is as follows:
//    - If the vectors are orthogonal, the result is 0.
//    - If the vectors are parallel and point in the same direction, the result
//    is positive.
//    - If the vectors are parallel and point in opposite directions, the result
//    is negative.
inline double dot(const vector &a, const vector &b) {
  if (a.size() != b.size()) {
    throw std::invalid_argument(
        "Vectors must be of the same size for dot product");
  }

  double result = 0.0;
  for (int i = 0; i < a.size(); ++i) {
    result += a[i] * b[i];
  }
  return result;
}

// Multiplies two matrices A and B and returns the resulting matrix C
// The resulting matrix C has dimensions (A.rows() x B.cols())
inline matrix multiply(const matrix &A, const matrix &B) {
  if (A.cols() != B.rows()) {
    throw std::invalid_argument(
        "Matrix A's columns must match Matrix B's rows for multiplication");
  }

  matrix C(A.rows(), B.cols());
  for (int i = 0; i < A.rows(); ++i) {
    for (int j = 0; j < B.cols(); ++j) {
      C.data()[i * B.cols() + j] = 0.0;
      for (int k = 0; k < A.cols(); ++k) {
        C.data()[i * B.cols() + j] +=
            A.data()[i * A.cols() + k] * B.data()[k * B.cols() + j];
      }
    }
  }
  return C;
}

// Multiplies a matrix A by a scalar value and returns the resulting matrix C
// The resulting matrix C has the same dimensions as A
inline matrix multiply(const matrix &A, const double scalar) {
  matrix C(A.rows(), A.cols());
  for (int i = 0; i < A.rows(); ++i) {
    for (int j = 0; j < A.cols(); ++j) {
      C.data()[i * A.cols() + j] = A.data()[i * A.cols() + j] * scalar;
    }
  }
  return C;
}

inline vector multiply(const matrix &A, const vector &v) {
  if (A.cols() != v.size()) {
    throw std::invalid_argument(
        "Matrix columns must match vector size for multiplication");
  }

  vector result(A.rows());
  for (int i = 0; i < A.rows(); ++i) {
    result.data()[i] = 0.0;
    for (int j = 0; j < A.cols(); ++j) {
      result.data()[i] += A.data()[i * A.cols() + j] * v.data()[j];
    }
  }
  return result;
}

// Computes the determinant of a square matrix A
// The determinant is a scalar value that can be used to determine if the matrix
// is invertible (non-zero determinant) or singular (zero determinant)
inline double determinant(const matrix &A) {
  if (A.rows() != A.cols()) {
    throw std::invalid_argument("Matrix must be square to compute determinant");
  }

  int n = A.rows();
  if (n == 1) {
    return A(0, 0);
  } else if (n == 2) {
    return A(0, 0) * A(1, 1) - A(0, 1) * A(1, 0);
  } else {
    double det = 0.0;
    for (int j = 0; j < n; ++j) {
      matrix submatrix(n - 1, n - 1);
      for (int i = 1; i < n; ++i) {
        int sub_col = 0;
        for (int k = 0; k < n; ++k) {
          if (k == j)
            continue;
          submatrix.data()[(i - 1) * (n - 1) + sub_col] = A(i, k);
          ++sub_col;
        }
      }
      det += (j % 2 == 0 ? 1 : -1) * A(0, j) * determinant(submatrix);
    }
    return det;
  }
}

} // namespace llann