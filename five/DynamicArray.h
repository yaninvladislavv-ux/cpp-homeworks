
#pragma once
#include <iostream>

template <typename T>
class Array{
private:
    T* data;
    int size;

    void checkValue(T value);
    Array& arithmetic(const Array* other, T scalar, bool subtract);

public:
    Array(int size);
    ~Array();

    Array(const Array& other);
    Array& operator=(const Array& other);

    // Часть 5
    Array(Array&& other) noexcept;
    Array& operator=(Array&& other) noexcept;

    void PrintArray();
    void setArray(int index, T value);
    T getArray(int index);
    void AddEndArray(T n);
    void addArray(const Array& other);
    void subArray(const Array& other);

    class ElementProxy{
    private:
        Array& arr;
        int index;

    public:
        ElementProxy(Array& arr, int index)
            : arr(arr), index(index){}

        operator T() const{
            return arr.getArray(index);
        }

        ElementProxy& operator=(T value){
            arr.setArray(index, value);
            return *this;
        }

        ElementProxy& operator=(const ElementProxy& other){
            return *this = static_cast<T>(other);
        }

        friend std::ostream& operator<<(std::ostream& out,
                                       const ElementProxy& value){
            return out << static_cast<T>(value);
        }
    };

    ElementProxy operator[](int index);
    const T& operator[](int index) const;

    bool operator==(const Array& other) const;
    bool operator!=(const Array& other) const;

    Array& operator+=(const Array& other);
    Array& operator-=(const Array& other);

    Array& operator+=(T value);
    Array& operator-=(T value);

    T* begin();
    T* end();

    const T* begin() const;
    const T* end() const;

    double distance(const Array& other) const;

    template <typename U>
    friend std::ostream& operator<<(std::ostream& out,
                                   const Array<U>& arr);
};

#include "DynamicArray.tpp"
