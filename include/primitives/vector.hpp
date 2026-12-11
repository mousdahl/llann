// Vector class header file

#include <utility>
#include <initializer_list>

namespace llann {
class vector {
  int _size = 0;
  double *_data = nullptr;

  void reset() {
    if (_data != nullptr) {
      delete[] _data;
      _data = nullptr;
    }
    _size = 0;
  }

  vector &copy(const vector &other) {
    if (this != &other) {
      reset();

      this->_size = other._size;
      this->_data = new double[_size];
      for (int i = 0; i < _size; i++) {
        this->_data[i] = other._data[i];
      }
    }
    return *this;
  }

  vector &move(vector &&other) noexcept {
    if (this != &other) {
      reset();

      this->_size = other._size;
      this->_data = other._data;
      other._data = nullptr;
      other._size = 0;
    }
    return *this;
  }

public:
  vector(int size) {
    this->_size = size;
    this->_data = new double[size];
    for (int i = 0; i < size; i++) {
      this->_data[i] = 0.0;
    }
  }

  vector(std::initializer_list<double> init_list) {
    if (init_list.size() == 0) {
      throw std::invalid_argument("Initializer list cannot be empty");
    }
    this->_size = static_cast<int>(init_list.size());
    this->_data = new double[_size];
    int index = 0;
    for (double value : init_list) {
      this->_data[index++] = value;
    }
  }

  vector(const vector &other) { copy(other); }

  vector(vector &&other) noexcept { move(std::move(other)); }

  vector &operator=(const vector &other) { return copy(other); }

  vector &operator=(vector &&other) noexcept { return move(std::move(other)); }

  ~vector() { reset(); }

  int size() const { return this->_size; }

  double *data() const { return this->_data; }

  double operator[](int index) const { return this->_data[index]; }
  double operator()(int index) const { return this->_data[index]; }

  void set(int index, double value) { this->_data[index] = value; }
};
} // namespace llann