#pragma once
#include <iostream>

template <typename T>
class Array{
private:
    T* data;
    int size;

    void checkValue(T value);

public:
    Array(int size);
    ~Array();
    void PrintArray();
    void setArray(int index, T value);
    T getArray(int index);
    Array(const Array& other);
    Array& operator=(const Array& other);
    void AddEndArray(T n);
    void addArray(const Array& other);
    void subArray(const Array& other);

    double distance(const Array& other) const;

    template <typename U>
    friend std::ostream& operator<<(std::ostream& out,
                                   const Array<U>& arr);
};

#include "DynamicArray.tpp"