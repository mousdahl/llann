// Matrix class header file

#include <utility>
#include <initializer_list>

namespace llann {
class matrix {
  int _rows = 0;
  int _cols = 0;
  double *_data = nullptr;

  void reset() {
    if (_data != nullptr) {
      delete[] _data;
      _data = nullptr;
    }
    _rows = 0;
    _cols = 0;
  }

  matrix &copy(const matrix &other) {
    if (this != &other) {
      reset();

      this->_rows = other._rows;
      this->_cols = other._cols;
      this->_data = new double[_rows * _cols];
      for (int i = 0; i < _rows * _cols; i++) {
        this->_data[i] = other._data[i];
      }
    }
    return *this;
  }

  matrix &move(matrix &&other) noexcept {
    if (this != &other) {
      reset();

      this->_rows = other._rows;
      this->_cols = other._cols;
      this->_data = other._data;
      other._data = nullptr;
      other._rows = 0;
      other._cols = 0;
    }
    return *this;
  }

public:
  matrix(int rows, int cols) {
    this->_rows = rows;
    this->_cols = cols;
    this->_data = new double[rows * cols];
    for (int i = 0; i < _rows * _cols; i++) {
      this->_data[i] = 0.0;
    }
  }

  matrix(std::initializer_list<std::initializer_list<double>> init_list) {

    if (init_list.size() == 0) {
      throw std::invalid_argument("Initializer list cannot be empty");
    }

    this->_rows = static_cast<int>(init_list.size());
    this->_cols = static_cast<int>(init_list.begin()->size());
    this->_data = new double[_rows * _cols];
    int index = 0;
    for (const auto &row : init_list) {
      if (row.size() == 0) {
        throw std::invalid_argument("Rows in initializer list cannot be empty");
      }
      if (static_cast<int>(row.size()) != _cols) {
        throw std::invalid_argument(
            "All rows must have the same number of columns");
      }
      for (double value : row) {
        this->_data[index++] = value;
      }
    }
  }

  matrix(const matrix &other) { copy(other); }

  matrix(matrix &&other) noexcept { move(std::move(other)); }

  matrix &operator=(const matrix &other) { return copy(other); }

  matrix &operator=(matrix &&other) noexcept { return move(std::move(other)); }

  static matrix identity(int size) {
    matrix out(size, size);
    for (int i = 0; i < size; ++i) {
      out.data()[i * size + i] = 1.0;
    }
    return out;
  }

  ~matrix() { reset(); }

  int rows() const { return this->_rows; }

  int cols() const { return this->_cols; }

  double *data() const { return this->_data; }

  double operator()(int row, int col) const {
    return this->_data[row * _cols + col];
  }

  void set(int row, int col, double value) {
    this->_data[row * _cols + col] = value;
  }
};
} // namespace llann