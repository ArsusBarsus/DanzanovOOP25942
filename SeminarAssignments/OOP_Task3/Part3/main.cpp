#include <iostream>
#include <memory>

int main() {
    // 1. std::unique_ptr - единоличное владение, автоматическое освобождение
    {
        std::unique_ptr<int> uPtr = std::make_unique<int>(100);
        std::cout << "unique_ptr value: " << *uPtr << "\n";
    } // Память освобождается автоматически при выходе из области видимости

    std::cout << "\n";

    // 2. std::shared_ptr + std::weak_ptr - безопасное отслеживание жизни объекта
    std::weak_ptr<int> observer;

    {
        std::shared_ptr<int> sPtr = std::make_shared<int>(555);
        observer = sPtr;

        if (auto locked = observer.lock()) {
            std::cout << "Object is alive! Value via weak_ptr: " << *locked << "\n";
        }
    } // sPtr уничтожен -> счётчик ссылок = 0 -> память освобождена

    if (observer.expired()) {
        std::cout << "Object has been destroyed! weak_ptr safely detected it (no dangling pointer).\n";
    }

    return 0;
}
