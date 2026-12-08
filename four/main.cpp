#include "DynamicArray4.h"
#include <string>
#include <cassert>

int main(){
    Array<int> a(3), b(2);

    a[0] = 3;
    a[1] = 4;
    a[2] = 5;

    b[0] = 1;
    b[1] = 2;

    // Обращение по индексу
    std::cout << "a[0]: " << a[0] << '\n';

    // Сравнение массивов
    Array<int> copy(a);

    std::cout << "a == copy: " << (a == copy) << '\n';
    std::cout << "a != b: " << (a != b) << '\n';

    // Сложение массивов
    a += b;
    std::cout << "a += b: " << a << '\n';
    assert(a.getArray(2) == 5);

    // Вычитание массивов
    a -= b;
    assert(a == copy);
    std::cout << "a -= b: " << a << '\n';

    // Сложение с числом
    a += 2;
    std::cout << "a += 2: " << a << '\n';

    // Вычитание числа
    a -= 1;
    std::cout << "a -= 1: " << a << '\n';

    // Изменение элементов через итераторы
    for(auto& x : a){
        x += 1;
    }

    // Вывод через константные итераторы
    const Array<int>& view = a;

    std::cout << "После цикла: ";

    for(const auto& x : view){
        std::cout << x << ' ';
    }

    std::cout << '\n';

    // Проверка выхода за границы
    try{
        a[10] = 1;
    }
    catch(const std::out_of_range& e){
        std::cout << e.what() << '\n';
    }

    // Проверка диапазона
    try{
        a[0] = 150;
    }
    catch(const std::invalid_argument& e){
        std::cout << e.what() << '\n';
    }

    // Проверка диапазона при сложении
    try{
        a += 100;
    }
    catch(const std::invalid_argument& e){
        std::cout << e.what() << '\n';
    }

    // Массив строк
    Array<std::string> words(2);

    words[0] = "Hello";
    words[1] = "World";

    std::cout << words << '\n';

    // Евклидово расстояние
    std::cout << "Расстояние: " << a.distance(copy) << '\n';

    return 0;
}