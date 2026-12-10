// Vector class header file

namespace llann 
{
    class vector {
        int _size = 0;
        double* _data = nullptr;
        
        void reset() {
            if (_data != nullptr) {
                delete[] _data;
                _data = nullptr;
            }
            _size = 0;
        }

        vector& copy(const vector& other) {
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

        vector& move(vector&& other) noexcept {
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
        vector(int _size) {
            this->_size = _size;
            this->_data = new double[_size];  
            for (int i = 0; i < _size; i++) {
                this->_data[i] = 0.0;
            }
        }

        vector(const vector& other) {
            copy(other);
        }

        vector(vector&& other) noexcept {
            move(std::move(other));
        }

        vector& operator=(const vector& other) {
            return copy(other);
        }

        vector& operator=(vector&& other) noexcept {
            return move(std::move(other));
        }

        ~vector() {
            reset();
        }

        int size() const {
            return this->_size;
        }

        double* data() const {
            return this->_data;
        }

        double operator[](int index) const {
            return this->_data[index];
        }
    };
} // namespace llann