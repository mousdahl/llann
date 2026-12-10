// Matrix class header file

namespace llann 
{
    class matrix {
        int _rows = 0;
        int _cols = 0;
        double* _data = nullptr;

        void reset() {
            if (_data != nullptr) {
                delete[] _data;
                _data = nullptr;
            }
            _rows = 0;
            _cols = 0;
        }

        matrix& copy(const matrix& other) {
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

        matrix& move(matrix&& other) noexcept {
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
        matrix(int _rows, int _cols) {
            this->_rows = _rows;
            this->_cols = _cols;
            this->_data = new double[_rows * _cols];
            for (int i = 0; i < _rows * _cols; i++) {
                this->_data[i] = 0.0;
            }
        }

        matrix(const matrix& other) {
            copy(other);
        }

        matrix(matrix&& other) noexcept {
            move(std::move(other));
        }

        matrix& operator=(const matrix& other) {
            return copy(other);
        }

        matrix& operator=(matrix&& other) noexcept {
            return move(std::move(other));
        }

        ~matrix() {
            reset();
        }

        int rows() const {
            return this->_rows;
        }

        int cols() const {
            return this->_cols;
        }

        double* data() const {
            return this->_data;
        }

        double operator()(int row, int col) const {
            return this->_data[row * _cols + col];
        }
    };
} // namespace llann