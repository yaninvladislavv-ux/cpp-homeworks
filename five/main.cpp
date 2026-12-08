
#include "DynamicArray.h"
#include <utility>
#include <cassert>

// Передача массива по значению
void testArray(Array<int> arr){
    std::cout << "Массив внутри функции: " << arr << '\n';

    std::cout << "Адрес памяти: "
              << static_cast<const void*>(arr.begin()) << '\n';
}

int main(){
    Array<int> a(3);

    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    // Задание 1. Копирующее присваивание
    Array<int> b(2);
    b = a;

    std::cout << "Копирование: " << b << '\n';

    assert(a == b);
    assert(a.begin() != b.begin());

    // Самоприсваивание
    a = a;

    std::cout << "Самоприсваивание: " << a << '\n';

    // Цепочечное присваивание
    Array<int> c(1);

    c = b = a;

    std::cout << "Цепочечное присваивание: " << c << '\n';

    assert(a == b && b == c);

    // Задание 4. Передача с копированием
    std::cout << "\nПередача с копированием:\n";

    std::cout << "Исходный адрес: "
              << static_cast<const void*>(a.begin()) << '\n';

    testArray(a);

    std::cout << "После копирования: " << a << '\n';

    // Передача с перемещением
    std::cout << "\nПередача с перемещением:\n";

    std::cout << "Исходный адрес: "
              << static_cast<const void*>(a.begin()) << '\n';

    testArray(std::move(a));

    std::cout << "После перемещения: " << a << '\n';

    assert(a.begin() == nullptr);
    assert(a.begin() == a.end());

    // Задание 2. Move-конструктор
    int* oldAddress = b.begin();

    Array<int> d(std::move(b));

    std::cout << "\nMove-конструктор:\n";
    std::cout << "d: " << d << '\n';
    std::cout << "b: " << b << '\n';

    assert(d.begin() == oldAddress);
    assert(b.begin() == nullptr);
    assert(b.begin() == b.end());

    // Задание 3. Move-оператор присваивания
    Array<int> e(2);

    oldAddress = d.begin();

    e = std::move(d);

    std::cout << "\nMove-присваивание:\n";
    std::cout << "e: " << e << '\n';
    std::cout << "d: " << d << '\n';

    assert(e.begin() == oldAddress);
    assert(d.begin() == nullptr);
    assert(d.begin() == d.end());

    // Самоприсваивание при перемещении
    e = std::move(e);

    std::cout << "Move-самоприсваивание: " << e << '\n';

    assert(e.begin() == oldAddress);
    assert(e == c);

    // Повторное использование перемещённого массива
    a.AddEndArray(50);

    std::cout << "\nПовторное использование a: " << a << '\n';

    assert(a.getArray(0) == 50);

    std::cout << "\nВсе проверки пройдены!\n";

    return 0;
}
