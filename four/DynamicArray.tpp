#include <limits>
#include <type_traits>
#include <stdexcept>
#include <cmath>
#include <typeinfo>
#include "DynamicArray4.h"
template <typename T>
Array<T>::Array(int size) : size(size){
    data = new T[size]();
}

template <typename T>
Array<T>::~Array(){
    delete[] data;
}

template <typename T>
void Array<T>::PrintArray(){
    for(int i = 0; i < size; i++){
        std::cout << data[i] << " ";
    }
}

template <typename T>
void Array<T>::checkValue(T value){
    if constexpr (std::is_integral_v<T>){
        if(value > 100){
            throw std::invalid_argument("Выход за диапазон");
        }

        if constexpr (std::is_signed_v<T>){
            if(value < -100){
                throw std::invalid_argument("Выход за диапазон");
            }
        }
    }
}

template <typename T>
void Array<T>::setArray(int index, T value){
    if(index < 0 || index >= size){
        throw std::out_of_range("Выход за границы массива");
    }

    checkValue(value);
    data[index] = value;
}

template <typename T>
T Array<T>::getArray(int index){
    if(index < 0 || index >= size){
        throw std::out_of_range("Выход за границы массива");
    }

    return data[index];
}

// Конструктор копирования
template <typename T>
Array<T>::Array(const Array& other){
    size = other.size;
    data = new T[size];

    try{
        for(int i = 0; i < size; i++){
            data[i] = other.data[i];
        }
    }
    catch(...){
        delete[] data;
        throw;
    }
}

// Копирующее присваивание
template <typename T>
Array<T>& Array<T>::operator=(const Array& other){
    if(this != &other){
        T* NewData = new T[other.size];

        try{
            for(int i = 0; i < other.size; i++){
                NewData[i] = other.data[i];
            }
        }
        catch(...){
            delete[] NewData;
            throw;
        }

        delete[] data;
        data = NewData;
        size = other.size;
    }

    return *this;
}

// Добавление элемента в конец массива
template <typename T>
void Array<T>::AddEndArray(T n){
    checkValue(n);

    T* NewData = new T[size + 1];

    try{
        for(int i = 0; i < size; i++){
            NewData[i] = data[i];
        }

        NewData[size] = n;
    }
    catch(...){
        delete[] NewData;
        throw;
    }

    delete[] data;
    data = NewData;
    size++;
}

// Сложение массивов
template <typename T>
void Array<T>::addArray(const Array& other){
    *this += other;
}

// Вычитание массивов
template <typename T>
void Array<T>::subArray(const Array& other){
    *this -= other;
}

// Перегрузка оператора вывода
template <typename T>
std::ostream& operator<<(std::ostream& out,
                         const Array<T>& arr){
    for(int i = 0; i < arr.size; i++){
        out << arr.data[i] << " ";
    }

    return out;
}

// Евклидово расстояние
template <typename T>
double Array<T>::distance(const Array& other) const{
    if constexpr (std::is_arithmetic_v<T>){
        if(size != other.size){
            throw std::invalid_argument("Размеры массивов не совпадают");
        }

        long double sum = 0;

        for(int i = 0; i < size; i++){
            long double diff = static_cast<long double>(data[i])
                               - other.data[i];

            sum += diff * diff;
        }

        return std::sqrt(sum);
    }
    else{
        throw std::bad_typeid();
    }
}

// Обращение по индексу
template <typename T>
typename Array<T>::ElementProxy Array<T>::operator[](int index){
    if(index < 0 || index >= size){
        throw std::out_of_range("Выход за границы массива");
    }

    return ElementProxy(*this, index);
}

// Обращение по индексу для константного массива
template <typename T>
const T& Array<T>::operator[](int index) const{
    if(index < 0 || index >= size){
        throw std::out_of_range("Выход за границы массива");
    }

    return data[index];
}

// Оператор равенства
template <typename T>
bool Array<T>::operator==(const Array& other) const{
    if(size != other.size){
        return false;
    }

    for(int i = 0; i < size; i++){
        if(!(data[i] == other.data[i])){
            return false;
        }
    }

    return true;
}

// Оператор неравенства
template <typename T>
bool Array<T>::operator!=(const Array& other) const{
    return !(*this == other);
}

// Общая реализация сложения и вычитания
template <typename T>
Array<T>& Array<T>::arithmetic(const Array* other,
                               T scalar, bool subtract){
    if constexpr (std::is_arithmetic_v<T>){
        Array result(*this);

        for(int i = 0; i < size; i++){
            T value = other ? (i < other->size ? other->data[i] : T{}) : scalar;

            if constexpr (std::is_integral_v<T>){
                long double left = data[i];
                long double right = value;
                long double sum = subtract ? left - right : left + right;

                if(sum > 100 || sum < -100 ||
                   sum < std::numeric_limits<T>::lowest() ||
                   sum > std::numeric_limits<T>::max()){
                    throw std::invalid_argument("Выход за диапазон");
                }

                result.setArray(i, static_cast<T>(sum));
            }
            else{
                result.setArray(i, subtract ? data[i] - value : data[i] + value);
            }
        }

        *this = result;
        return *this;
    }
    else{
        throw std::bad_typeid();
    }
}

// Сложение с массивом
template <typename T>
Array<T>& Array<T>::operator+=(const Array& other){
    return arithmetic(&other, T{}, false);
}

// Вычитание массива
template <typename T>
Array<T>& Array<T>::operator-=(const Array& other){
    return arithmetic(&other, T{}, true);
}

// Сложение с числом
template <typename T>
Array<T>& Array<T>::operator+=(T value){
    checkValue(value);
    return arithmetic(nullptr, value, false);
}

// Вычитание числа
template <typename T>
Array<T>& Array<T>::operator-=(T value){
    checkValue(value);
    return arithmetic(nullptr, value, true);
}

// Итераторы
template <typename T>
T* Array<T>::begin(){
    return data;
}

template <typename T>
T* Array<T>::end(){
    return data + size;
}

// Константные итераторы
template <typename T>
const T* Array<T>::begin() const{
    return data;
}

template <typename T>
const T* Array<T>::end() const{
    return data + size;
}