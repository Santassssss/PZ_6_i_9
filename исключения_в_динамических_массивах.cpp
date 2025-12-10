#include <iostream>
#include <stdexcept>

class dArray {
public:
    dArray(unsigned int size) : size(size) {
        numbers = new int[size];
    }

    ~dArray() {
        delete[] numbers;
    }

    void showDNums() const {
        for (int i{}; i < size; ++i) {
            std::cout << *(numbers + i) << " ";
        }
        std::cout << "\n";
        return;
    }

    void setValue(int ind, int value) {
        if (ind < 0 || ind >= size) {
            throw std::out_of_range("Index out of range in setValue");
        }
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Value must be between -100 and 100");
        }
        *(numbers + ind) = value;
    }

    int getValue(int ind) const {
        if (ind < 0 || ind >= size) {
            throw std::out_of_range("Index out of range in getValue");
        }
        return *(numbers + ind);
    }

    void addToArray(int value) {
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Value must be between -100 and 100");
        }
        int* newNumbers{ new int[size + 1] };
        for (int i{}; i < size; ++i) {
            *(newNumbers + i) = *(numbers + i);
        }
        *(newNumbers + size) = value;
        delete[] numbers;
        numbers = newNumbers;
        size = size + 1;
    }

    void sumArrays(dArray arr) {
        int minSize = (arr.size < size) ? arr.size : size;
        for (int i{}; i < minSize; ++i) {
            *(numbers + i) += *(arr.numbers + i);
        }
    }

    void difArrays(dArray arr) {
        int minSize = (arr.size < size) ? arr.size : size;
        for (int i{}; i < minSize; ++i) {
            *(numbers + i) -= *(arr.numbers + i);
        }
    }

    dArray(const dArray& arr) {
        size = arr.size;
        numbers = new int[size];
        for (int i{}; i < size; ++i) {
            *(numbers + i) = *(arr.numbers + i);
        }
    }

    unsigned int size;
    int* numbers;
};

int main()
{
    setlocale(LC_ALL, "Russian");
    dArray arr1{ 5 };
    for (int i{}; i < arr1.size; ++i) {
        *(arr1.numbers + i) = rand() % 201 - 100;
    }

    arr1.showDNums();

    // Демонстрация работы исключений
    try {
        // Попытка присвоить значение вне диапазона -100..100
        arr1.setValue(2, 150);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    try {
        // Попытка получить значение по несуществующему индексу
        int value = arr1.getValue(10);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    try {
        // Попытка установить значение по несуществующему индексу
        arr1.setValue(-1, 50);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    try {
        // Попытка добавить значение вне диапазона -100..100
        arr1.addToArray(200);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    // Корректные операции для проверки, что программа продолжает работать
    try {
        arr1.setValue(2, 50);
        std::cout << "arr1[2] = " << arr1.getValue(2) << std::endl;
        arr1.addToArray(75);
        arr1.showDNums();
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}