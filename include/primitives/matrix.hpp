// Matrix class header file

namespace llann 
{
    class matrix {
        int rows;
        int cols;
        double* data;

        public:
        matrix(int rows, int cols) {
            this->rows = rows;
            this->cols = cols;
            this->data = new double[rows * cols];
            for (int i = 0; i < rows * cols; i++) {
                this->data[i] = 0.0;
            }
        }

        ~matrix() {
            delete[] this->data;
        }
    };
} // namespace llann