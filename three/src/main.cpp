#include <iostream>
#include <string>
#include "DynamicArray3.h"

int main(){
    Array<int> arr1(3);
    Array<int> arr2(3);

    arr1.setArray(0, 3);
    arr1.setArray(1, 4);
    arr1.setArray(2, 0);

    arr2.setArray(0, 0);
    arr2.setArray(1, 0);
    arr2.setArray(2, 0);

    std::cout << "Первый массив: " << arr1 << "\n";
    std::cout << "Второй массив: " << arr2 << "\n";

    std::cout << "Расстояние: "
              << arr1.distance(arr2) << "\n";

    // Массив строк
    Array<std::string> arr3(2);

    arr3.setArray(0, "Hello");
    arr3.setArray(1, "World");
    arr3.AddEndArray("C++");

    std::cout << "Массив строк: " << arr3 << "\n";

    // Проверка диапазона
    try{
        arr1.setArray(0, 150);
    }
    catch(const std::invalid_argument& e){
        std::cout << e.what() << "\n";
    }

    // Проверка размеров
    try{
        Array<int> arr4(5);
        arr1.distance(arr4);
    }
    catch(const std::invalid_argument& e){
        std::cout << e.what() << "\n";
    }

    // Проверка типа данных
    try{
        arr3.distance(arr3);
    }
    catch(const std::bad_typeid& e){
        std::cout << "Нельзя вычислить расстояние для строк\n";
    }

    return 0;
}