// Vector class header file

namespace llann 
{
    class vector {
    private:
        int size;
        double* data;

    public:
        vector(int size) {
            this->size = size;
            this->data = new double[size];  
            for (int i = 0; i < size; i++) {
                this->data[i] = 0.0;
            }
        }

        ~vector() {
            delete[] this->data;
        }
    };
} // namespace llann