#include <iostream>


int main() { 

    // 1. Создать указатель на одно значение и на массив (5 - 10 элементов)
    int* singlePtr = new int(42);

    int size = 6;
    int* arr = new int[size];

    // 2. Массив заполнить значениями и вывести хранящиеся в нем значения
    std::cout << "2. Initial dynamic array\n";
    for (int i = 0; i < size; ++i) {
        arr[i] = (i + 1) * 10; // 10, 20, 30, 40, 50, 60
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    // 3. Продемонстрировать создание “висячего” указателя
    std::cout << "3. Dangling pointer demonstration\n";
    int* danglingPtr = singlePtr;
    delete singlePtr;
    singlePtr = nullptr;
    std::cout << "Address stored in danglingPtr: " << danglingPtr << "\n";

    // 4. Показать в чем может состоять опасность его появления
    int* newSingle = new int(999);
    std::cout << "New int(999) at: " << newSingle << "\n";
    std::cout << "Dereferencing danglingPtr (*danglingPtr): " << *danglingPtr << " (UB!)\n";
    danglingPtr = nullptr;
    delete newSingle;
    newSingle = nullptr;
    std::cout << "\n";

    // 5. Добавить элемент в середину массива, вывести новое содержимое массива
    int insertIndex = size / 2;
    int newValue = 99;
    int newSize = size + 1;

    int* newArr = new int[newSize];

    for (int i = 0; i < insertIndex; ++i) {
        newArr[i] = arr[i];
    }
    newArr[insertIndex] = newValue;
    for (int i = insertIndex; i < size; ++i) {
        newArr[i + 1] = arr[i];
    }

    delete[] arr;
    arr = newArr;
    size = newSize;

    std::cout << "5. Array after inserting " << newValue << " in the middle \n";
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    // 6. Продемонстрировать правильное очищение памяти
    delete[] arr;
    arr = nullptr;
    std::cout << "6. Memory cleared succesfully, arr = nullptr\n";

    return 0;
}
