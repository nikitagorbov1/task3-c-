#include <iostream>
#include <string>
#include <utility>
#include <stdexcept>
#include <windows.h>

// Шаблонный класс ассоциативного массива
template<typename KeyType, typename ValueType>
class AssociativeArray {
private:
    // Внутренняя структура для хранения пары ключ-значение
    struct Pair {
        KeyType key;
        ValueType value;

        Pair() = default;
        Pair(const KeyType& k, const ValueType& v) : key(k), value(v) {}
    };

    Pair* data;           // динамический массив пар
    size_t capacity;      // вместимость массива
    size_t size;          // текущее количество элементов

    // Изменение размера массива при необходимости
    void resize() {
        capacity = (capacity == 0) ? 4 : capacity * 2;
        Pair* newData = new Pair[capacity];

        for (size_t i = 0; i < size; ++i) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
    }

    // Поиск индекса по ключу
    int findIndex(const KeyType& key) const {
        for (size_t i = 0; i < size; ++i) {
            if (data[i].key == key) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    // Конструктор
    AssociativeArray() : data(nullptr), capacity(0), size(0) {}

    // Деструктор
    ~AssociativeArray() {
        delete[] data;
    }

    // Конструктор копирования
    AssociativeArray(const AssociativeArray& other)
        : data(nullptr), capacity(other.capacity), size(other.size) {
        if (capacity > 0) {
            data = new Pair[capacity];
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
    }

    // Оператор присваивания
    AssociativeArray& operator=(const AssociativeArray& other) {
        if (this != &other) {
            delete[] data;

            capacity = other.capacity;
            size = other.size;

            if (capacity > 0) {
                data = new Pair[capacity];
                for (size_t i = 0; i < size; ++i) {
                    data[i] = other.data[i];
                }
            }
            else {
                data = nullptr;
            }
        }
        return *this;
    }

    // Оператор доступа по ключу (создает элемент, если ключ не существует)
    ValueType& operator[](const KeyType& key) {
        int index = findIndex(key);

        if (index != -1) {
            return data[index].value;
        }

        // Добавляем новую пару
        if (size >= capacity) {
            resize();
        }

        data[size] = Pair(key, ValueType());
        return data[size++].value;
    }

    // Константный доступ по ключу (бросает исключение, если ключ не найден)
    const ValueType& at(const KeyType& key) const {
        int index = findIndex(key);
        if (index == -1) {
            throw std::out_of_range("Ключ не найден");
        }
        return data[index].value;
    }

    // Проверка наличия ключа
    bool contains(const KeyType& key) const {
        return findIndex(key) != -1;
    }

    // Удаление элемента по ключу
    bool erase(const KeyType& key) {
        int index = findIndex(key);
        if (index == -1) {
            return false;
        }

        // Сдвигаем все элементы влево
        for (size_t i = static_cast<size_t>(index); i < size - 1; ++i) {
            data[i] = data[i + 1];
        }

        size--;
        return true;
    }

    // Получение количества элементов
    size_t getSize() const {
        return size;
    }

    // Проверка на пустоту
    bool isEmpty() const {
        return size == 0;
    }

    // Очистка всех элементов
    void clear() {
        delete[] data;
        data = nullptr;
        capacity = 0;
        size = 0;
    }

    // Вывод всех элементов
    void print() const {
        std::cout << "Ассоциативный массив (размер: " << size << "):\n";
        for (size_t i = 0; i < size; ++i) {
            std::cout << "  [" << data[i].key << "] = " << data[i].value << "\n";
        }
    }
};

int main() {
    // Настройка кодировки для корректного отображения русского языка в Windows
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "=== Демонстрация 1: Словарь <string, int> ===\n";
    AssociativeArray<std::string, int> ages;

    // Добавление элементов
    ages["Алиса"] = 25;
    ages["Боб"] = 30;
    ages["Чарли"] = 35;

    ages.print();

    // Изменение значения
    ages["Боб"] = 31;
    std::cout << "\nПосле изменения возраста Боб:\n";
    ages.print();

    // Проверка наличия ключа
    std::cout << "\nЕсть ли ключ 'Давид'? "
        << (ages.contains("Давид") ? "Да" : "Нет") << std::endl;

    // Безопасный доступ
    try {
        std::cout << "Возраст Алисы: " << ages.at("Алиса") << std::endl;
        std::cout << "Возраст Давида: " << ages.at("Давид") << std::endl;
    }
    catch (const std::out_of_range& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    // Удаление элемента
    ages.erase("Чарли");
    std::cout << "\nПосле удаления Чарли:\n";
    ages.print();

    std::cout << "\n=== Демонстрация 2: Словарь <int, string> ===\n";
    AssociativeArray<int, std::string> codes;

    codes[200] = "ОК";
    codes[404] = "Не найдено";
    codes[500] = "Внутренняя ошибка сервера";

    codes.print();

    std::cout << "\nКод 404: " << codes[404] << std::endl;

    // Добавление нового элемента
    codes[201] = "Создано";
    std::cout << "\nПосле добавления кода 201:\n";
    codes.print();

    std::cout << "\n=== Демонстрация 3: Словарь <double, double> ===\n";
    AssociativeArray<double, double> mathConstants;

    mathConstants[3.14159] = 3.14159;  // π
    mathConstants[2.71828] = 2.71828;  // e
    mathConstants[1.41421] = 1.41421;  // √2

    mathConstants.print();

    // Копирование и присваивание
    std::cout << "\n=== Демонстрация 4: Копирование словаря ===\n";
    AssociativeArray<std::string, int> agesCopy = ages;  // конструктор копирования
    std::cout << "Оригинал:\n";
    ages.print();
    std::cout << "Копия:\n";
    agesCopy.print();

    AssociativeArray<std::string, int> agesAssigned;
    agesAssigned = ages;  // оператор присваивания
    std::cout << "После присваивания:\n";
    agesAssigned.print();

    // Очистка
    std::cout << "\n=== Демонстрация 5: Очистка словаря ===\n";
    std::cout << "Размер до очистки: " << ages.getSize() << std::endl;
    ages.clear();
    std::cout << "Размер после очистки: " << ages.getSize() << std::endl;
    std::cout << "Пустой? " << (ages.isEmpty() ? "Да" : "Нет") << std::endl;

    return 0;
}