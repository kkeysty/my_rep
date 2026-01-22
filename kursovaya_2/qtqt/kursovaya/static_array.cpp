#include <iostream>
#include <stdexcept>
#include <algorithm>

template<typename T, size_t Size>
class StaticArray {
private:
    T data[Size];

public:
    // Конструкторы
    StaticArray() = default;

    // Конструктор с инициализацией значением по умолчанию
    explicit StaticArray(const T& defaultValue) {
        std::fill(data, data + Size, defaultValue); //заполнение одним значением
    }

    // Конструктор копирования
    StaticArray(const StaticArray& other) {
        std::copy(other.data, other.data + Size, data); //копирование
    }

    /*
    // Конструктор перемещения
    StaticArray(StaticArray&& other) noexcept {
        std::move(other.data, other.data + Size, data);
    }
    */
    // Оператор присваивания копированием
    StaticArray& operator=(const StaticArray& other) {
        if (this != &other) {
            std::copy(other.data, other.data + Size, data);
        }
        return *this;
    }/*

    // Оператор присваивания перемещением
    StaticArray& operator=(StaticArray&& other) noexcept {
        if (this != &other) {
            std::move(other.data, other.data + Size, data);
        }
        return *this;
    }*/

    // Доступ к элементам с проверкой границ
    T& operator[](size_t index) { //возвращается указатель на переменную, подаётся индекс
        if (index >= Size) {
            throw std::out_of_range("Index " + std::to_string(index) +
                                   " is out of range for array of size " +
                                   std::to_string(Size));
        }
        return data[index];
    }

    /*
    // Константный доступ к элементам с проверкой границ
    const T& operator[](size_t index) const {
        if (index >= Size) {
            throw std::out_of_range("Index " + std::to_string(index) +
                                   " is out of range for array of size " +
                                   std::to_string(Size));
        }
        return data[index];
    }


    // Безопасный доступ к элементам (с проверкой границ)
    T& at(size_t index) {
        return operator[](index);
    }

    const T& at(size_t index) const {
        return operator[](index);
    }
    */

    // Доступ к первому элементу
    T& front() {
        if (Size == 0) {
            throw std::out_of_range("Cannot access front of empty array");
        }
        return data[0];
    }

    /*
    const T& front() const {
        if (Size == 0) {
            throw std::out_of_range("Cannot access front of empty array");
        }
        return data[0];
    }
    */

    // Доступ к последнему элементу
    T& back() {
        if (Size == 0) {
            throw std::out_of_range("Cannot access back of empty array");
        }
        return data[Size - 1];
    }

    /*
    const T& back() const {
        if (Size == 0) {
            throw std::out_of_range("Cannot access back of empty array");
        }
        return data[Size - 1];
    }*/

    // Итераторы
    T* begin() noexcept {
        return data; //указатель на начало массива
    }

    const T* begin() const noexcept {
        return data;
    }

    T* end() noexcept { //указатель на конец массива
        return data + Size;
    }

    const T* end() const noexcept {
        return data + Size;
    }

    // Размер массива
    constexpr size_t size() const noexcept { //при .size() возвращает размер массива
        return Size;
    }

    // Проверка на пустоту
    constexpr bool empty() const noexcept {
        return Size == 0;
    }

    // Заполнение массива значением
    void fill(const T& value) {
        std::fill(data, data + Size, value);
    }

    // Обмен содержимым с другим массивом
    void swap(StaticArray& other) noexcept {
        std::swap_ranges(data, data + Size, other.data);
    }

    // Доступ к внутреннему массиву
    T* getData() noexcept {
        return data;
    }

    const T* getData() const noexcept {
        return data;
    }
};

// Операторы сравнения
template<typename T, size_t Size>
bool operator==(const StaticArray<T, Size>& lhs, const StaticArray<T, Size>& rhs) {
    return std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template<typename T, size_t Size>
bool operator!=(const StaticArray<T, Size>& lhs, const StaticArray<T, Size>& rhs) {
    return !(lhs == rhs);
}

/*template<typename T, size_t Size>
bool operator<(const StaticArray<T, Size>& lhs, const StaticArray<T, Size>& rhs) {
    return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}


template<typename T, size_t Size>
bool operator>(const StaticArray<T, Size>& lhs, const StaticArray<T, Size>& rhs) {
    return rhs < lhs;
}

template<typename T, size_t Size>
bool operator<=(const StaticArray<T, Size>& lhs, const StaticArray<T, Size>& rhs) {
    return !(rhs < lhs);
}

template<typename T, size_t Size>
bool operator>=(const StaticArray<T, Size>& lhs, const StaticArray<T, Size>& rhs) {
    return !(lhs < rhs);
}
*/
// Функция для обмена
template<typename T, size_t Size>
void swap(StaticArray<T, Size>& lhs, StaticArray<T, Size>& rhs) noexcept {
    lhs.swap(rhs);
}

