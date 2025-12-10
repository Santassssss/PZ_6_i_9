#include <iostream>
#include <stdexcept>
#include <typeinfo>
#include <cmath>

template<typename T>
class Array {
private:
    T* data;
    size_t size;

public:
    Array(size_t size) : size(size) {
        data = new T[size];
    }

    ~Array() {
        delete[] data;
    }

    size_t getSize() const {
        return size;
    }

    // Обычный сеттер без проверки
    void set(size_t index, const T& value) {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        data[index] = value;
    }

    // Перегрузка оператора []
    T& operator[](size_t index) {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    // Функция вычисления евклидова расстояния
    template<typename U = T>
    typename std::enable_if<std::is_arithmetic<U>::value, double>::type
        distance(const Array<U>& other) const {
        if (size != other.size) {
            throw std::invalid_argument("Arrays must have same size");
        }

        double sum = 0.0;
        for (size_t i = 0; i < size; ++i) {
            double diff = static_cast<double>(data[i]) - static_cast<double>(other[i]);
            sum += diff * diff;
        }
        return sqrt(sum);
    }

    template<typename U = T>
    typename std::enable_if<!std::is_arithmetic<U>::value, double>::type
        distance(const Array<U>& other) const {
        throw std::bad_typeid();
    }

    // Перегрузка оператора вывода
    friend std::ostream& operator<<(std::ostream& os, const Array& arr) {
        os << "[";
        for (size_t i = 0; i < arr.size; ++i) {
            os << arr.data[i];
            if (i != arr.size - 1) {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }
};

// Специальный сеттер с проверкой для числовых типов
template<typename T>
void setWithCheck(Array<T>& arr, size_t index, const T& value) {
    static_assert(std::is_arithmetic<T>::value, "This function is for numeric types only");

    if (index >= arr.getSize()) {
        throw std::out_of_range("Index out of range");
    }
    if (value < 0) {
        throw std::invalid_argument("Negative values are not allowed");
    }
    arr[index] = value;
}

int main() {
    try {
        Array<int> arr1(3);
        setWithCheck(arr1, 0, 10);
        setWithCheck(arr1, 1, 20);
        setWithCheck(arr1, 2, 30);

        Array<int> arr2(3);
        setWithCheck(arr2, 0, 5);
        setWithCheck(arr2, 1, 15);
        setWithCheck(arr2, 2, 25);

        std::cout << "Array 1: " << arr1 << std::endl;
        std::cout << "Array 2: " << arr2 << std::endl;
        std::cout << "Distance: " << arr1.distance(arr2) << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}