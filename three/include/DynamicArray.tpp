#include <type_traits>
#include <stdexcept>
#include <cmath>
#include <typeinfo>
#include "DynamicArray3.h"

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
    if(size != other.size){
        throw std::out_of_range("Размеры массивов не совпадают");
    }

    for(int i = 0; i < size; i++){
        data[i] = data[i] + other.data[i];
    }
}

// Вычитание массивов
template <typename T>
void Array<T>::subArray(const Array& other){
    if(size != other.size){
        throw std::out_of_range("Размеры массивов не совпадают");
    }

    for(int i = 0; i < size; i++){
        data[i] = data[i] - other.data[i];
    }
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