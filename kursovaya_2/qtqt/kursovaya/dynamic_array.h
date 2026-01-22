#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <memory>
#ifndef DYNARR
#define DYNARR

template<typename T>
class DynamicArray {
private:
    T* data;
    size_t arraySize;
    size_t arrayCapacity;

    void reallocate(size_t newCapacity) {
        T* newData = new T[newCapacity];
        size_t elementsToCopy = (newCapacity < arraySize) ? newCapacity : arraySize;
        std::copy(data, data + elementsToCopy, newData);
        delete[] data;
        data = newData;
        arrayCapacity = newCapacity;
        arraySize = elementsToCopy;
    }

public:
    // Конструкторы
    DynamicArray() : data(nullptr), arraySize(0), arrayCapacity(0) {}

    explicit DynamicArray(size_t size, const T& defaultValue = T())
        : data(new T[size]), arraySize(size), arrayCapacity(size) {
        std::fill(data, data + arraySize, defaultValue);
    }

    // Конструктор копирования
    DynamicArray(const DynamicArray& other)
        : data(new T[other.arraySize]), arraySize(other.arraySize), arrayCapacity(other.arrayCapacity) {
        std::copy(other.data, other.data + arraySize, data);
    }

    // Оператор присваивания копированием
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            if (arrayCapacity < other.arraySize) {
                delete[] data;
                data = new T[other.arraySize];
                arrayCapacity = other.arraySize;
            }
            arraySize = other.arraySize;
            std::copy(other.data, other.data + arraySize, data);
        }
        return *this;
    }

    // Деструктор
    ~DynamicArray() {
        delete[] data;
    }

    // Доступ к элементам с проверкой границ
    T& operator[](size_t index) {
        if (index >= arraySize) {
            throw std::out_of_range("Index " + std::to_string(index) +
                                   " is out of range for array of size " +
                                   std::to_string(arraySize));
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= arraySize) {
            throw std::out_of_range("Index " + std::to_string(index) +
                                   " is out of range for array of size " +
                                   std::to_string(arraySize));
        }
        return data[index];
    }

    // Доступ к первому элементу
    T& front() {
        if (arraySize == 0) {
            throw std::out_of_range("Cannot access front of empty array");
        }
        return data[0];
    }

    const T& front() const {
        if (arraySize == 0) {
            throw std::out_of_range("Cannot access front of empty array");
        }
        return data[0];
    }

    // Доступ к последнему элементу
    T& back() {
        if (arraySize == 0) {
            throw std::out_of_range("Cannot access back of empty array");
        }
        return data[arraySize - 1];
    }

    const T& back() const {
        if (arraySize == 0) {
            throw std::out_of_range("Cannot access back of empty array");
        }
        return data[arraySize - 1];
    }

    // Итераторы
    T* begin() noexcept {
        return data;
    }

    const T* begin() const noexcept {
        return data;
    }

    T* end() noexcept {
        return data + arraySize;
    }

    const T* end() const noexcept {
        return data + arraySize;
    }

    // Размер массива
    size_t size() const noexcept {
        return arraySize;
    }

    // Емкость массива
    size_t capacity() const noexcept {
        return arrayCapacity;
    }

    // Проверка на пустоту
    bool empty() const noexcept {
        return arraySize == 0;
    }

    // Заполнение массива значением
    void fill(const T& value) {
        std::fill(data, data + arraySize, value);
    }

    // Добавление элемента в конец
    void push_back(const T& value) {
        if (arraySize >= arrayCapacity) {
            size_t newCapacity = (arrayCapacity == 0) ? 1 : arrayCapacity * 2;
            reallocate(newCapacity);
        }
        data[arraySize++] = value;
    }

    // Удаление последнего элемента
    void pop_back() {
        if (arraySize == 0) {
            throw std::out_of_range("Cannot pop back from empty array");
        }
        --arraySize;
    }

    // Обмен содержимым с другим массивом
    void swap(DynamicArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(arraySize, other.arraySize);
        std::swap(arrayCapacity, other.arrayCapacity);
    }

    // Очистка массива
    void clear() noexcept {
        arraySize = 0;
    }

    // Изменение размера массива
    void resize(size_t newSize, const T& defaultValue = T()) {
        if (newSize > arrayCapacity) {
            reallocate(newSize);
        }
        if (newSize > arraySize) {
            std::fill(data + arraySize, data + newSize, defaultValue);
        }
        arraySize = newSize;
    }
};

// Операторы сравнения
template<typename T>
bool operator==(const DynamicArray<T>& lhs, const DynamicArray<T>& rhs) {
    if (lhs.size() != rhs.size()) {
        return false;
    }
    return std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template<typename T>
bool operator!=(const DynamicArray<T>& lhs, const DynamicArray<T>& rhs) {
    return !(lhs == rhs);
}

// Функция для обмена
template<typename T>
void swap(DynamicArray<T>& lhs, DynamicArray<T>& rhs) noexcept {
    lhs.swap(rhs);
}

#endif
