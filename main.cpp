#include <iostream>
#include "MyString.h"
#include <windows.h>

using namespace std;

void demonstrateScenario(const char* description, const char* testString = nullptr) {
    cout << "\n=== " << description << " ===" << endl;

    if (testString) {
        // Используем конструктор с параметром
        MyString testObj(testString);
        testObj.print();
        testObj.update();
        // Деструктор вызовется автоматически при выходе из области видимости
    }
    else {
        // Ввод с клавиатуры
        MyString testObj;
        testObj.set();
        testObj.update();
    }
}

int main() {
    // Установка кодировки для русского языка
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    cout << "=== ДЕМОНСТРАЦИЯ РАБОТЫ КЛАССА MYSTRING (ВАРИАНТ 4) ===" << endl;
    cout << "Условие: если длина строки кратна 3, удаляются все цифры, делящиеся на 3" << endl;

    // Сценарий 1: Длина кратна 3, есть цифры делящиеся на 3
    demonstrateScenario("Сценарий 1: Длина кратна 3, есть цифры 3,6,9", "abc123def369");

    // Сценарий 2: Длина кратна 3, нет цифр делящихся на 3
    demonstrateScenario("Сценарий 2: Длина кратна 3, нет цифр 3,6,9", "hello147world");

    // Сценарий 3: Длина не кратна 3
    demonstrateScenario("Сценарий 3: Длина не кратна 3", "test1234");

    // Сценарий 4: Только цифры делящиеся на 3
    demonstrateScenario("Сценарий 4: Только цифры 3,6,9", "369369");

    // Сценарий 5: Пустая строка
    demonstrateScenario("Сценарий 5: Пустая строка", "");

    // Сценарий 6: Строка без цифр
    demonstrateScenario("Сценарий 6: Строка без цифр", "abcdefghijkl");

    // Сценарий 7: Ввод с клавиатуры
    cout << "\n=== Сценарий 7: Интерактивный ввод ===" << endl;
    MyString userString;
    userString.set();
    userString.update();
    userString.print();

    // Сценарий 8: Демонстрация конструктора копирования
    cout << "\n=== Сценарий 8: Конструктор копирования ===" << endl;
    MyString original("original258");
    cout << "Оригинальный объект: ";
    original.print();

    MyString copy = original;
    cout << "Скопированный объект: ";
    copy.print();

    cout << "Изменяем копию:" << endl;
    copy.update();

    cout << "Оригинал после изменения копии: ";
    original.print();
    cout << "Копия после изменения: ";
    copy.print();

    cout << "\n=== ПРОГРАММА ЗАВЕРШЕНА ===" << endl;

    return 0;
}