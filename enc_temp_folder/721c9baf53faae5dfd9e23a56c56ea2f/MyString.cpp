#include "MyString.h"
#include <cstring>
#include <fstream>
#include <iostream>

using namespace std;

// Конструктор без параметров
MyString::MyString() {
    cout << "Вызван конструктор без параметров" << endl;
    str = nullptr;
    length = 0;
}

// Конструктор с параметром
MyString::MyString(const char* s) {
    cout << "Вызван конструктор с параметром: \"" << (s ? s : "null") << "\"" << endl;
    if (s == nullptr) {
        str = nullptr;
        length = 0;
    }
    else {
        length = strlen(s);
        allocateMemory(length + 1);  // ДОБАВЬТЕ ЭТУ СТРОКУ!
        copyString(s);               // ДОБАВЬТЕ ЭТУ СТРОКУ!
    }
}

// Конструктор копирования
MyString::MyString(const MyString& other) {
    cout << "Вызван конструктор копирования" << endl;
    if (other.str == nullptr) {
        str = nullptr;
        length = 0;
    }
    else {
        length = other.length;
        allocateMemory(length + 1); 
        copyString(other.str);     
    }
}

// Деструктор
MyString::~MyString() {
    cout << "Вызван деструктор";
    if (str != nullptr) {
        cout << " для строки: \"" << str << "\"";
        delete[] str;
    }
    else {
        cout << " для пустой строки";
    }
    cout << endl;
}

// Метод ввода строки
void MyString::set() {
    cout << "Вызван метод set() - ввод строки" << endl;

    // Освобождаем старую память
    if (str != nullptr) {
        delete[] str;
        str = nullptr;
    }

    cout << "Введите строку: ";
    char buffer[1000];
    cin.getline(buffer, 1000);

    length = strlen(buffer);
    if (length > 0) {
        allocateMemory(length + 1); 
        copyString(buffer);         
        cout << "Строка успешно введена: \"" << str << "\" (длина: " << length << ")" << endl;
    }
    else {
        cout << "Введена пустая строка" << endl;
        length = 0;
    }
}

void MyString::update() {
    cout << "Вызван метод update() - изменение строки" << endl;

    if (str == nullptr || length == 0) {
        cout << "Строка пустая, нечего изменять" << endl;
        return;
    }

    cout << "Исходная строка: \"" << str << "\" (длина: " << length << ")" << endl;

    // Проверяем, кратна ли длина 3
    if (length % 3 != 0) {
        cout << "Длина строки (" << length << ") не кратна 3, изменения не выполняются" << endl;
        return;
    }

    cout << "Длина строки (" << length << ") кратна 3, выполняется удаление цифр, делящихся на 3" << endl;

    // Создаем временный буфер для новой строки
    char* newStr = new char[length + 1];
    int newIndex = 0;

    // Копируем символы, пропуская цифры, делящиеся на 3
    for (int i = 0; i < length; i++) {
        char currentChar = str[i];
        if (!(isDigit(currentChar) && isDivisibleByThree(currentChar))) {
            newStr[newIndex++] = currentChar;
        }
    }
    newStr[newIndex] = '\0';

    // ВМЕСТО сохранения в файл - просто выводим обе строки
    cout << "Исходная строка для файла: " << str << endl;
    cout << "Измененная строка для файла: " << newStr << endl;
    cout << "(В реальной программе здесь было бы сохранение в файл)" << endl;

    // Заменяем старую строку новой
    delete[] str;
    length = newIndex;
    if (length > 0) {
        allocateMemory(length + 1);
        copyString(newStr);
    }
    else {
        str = nullptr;
    }
    delete[] newStr;

    cout << "Измененная строка: \"" << (str ? str : "") << "\" (длина: " << length << ")" << endl;
}

// Метод вывода строки
void MyString::print() const {
    cout << "Вызван метод print() - вывод строки: ";
    if (str != nullptr) {
        cout << "\"" << str << "\"";
    }
    else {
        cout << "null";
    }
    cout << " (длина: " << length << ")" << endl;
}


// Вспомогательный метод для выделения памяти
void MyString::allocateMemory(int size) {
    str = new char[size];
}

// Вспомогательный метод для копирования строки
void MyString::copyString(const char* source) {
    strcpy_s(str, length + 1, source);
}

// Проверка, является ли символ цифрой
bool MyString::isDigit(char c) const {
    return (c >= '0' && c <= '9');
}

// Проверка, делится ли цифра на 3
bool MyString::isDivisibleByThree(char c) const {
    if (!isDigit(c)) return false;
    /* int digit = c - '0'; — это классический прием в C/C++ для преобразования символа-цифры в соответствующее числовое значение. */
    // Подробнее:
    // '5' имеет ASCII код 53
    // '0' имеет ASCII код 48
    // 53 - 48 = 5 — получаем числовое значение 5
    int digit = c - '0';
    return (digit % 3 == 0 && digit != 0); // 0 не считается делящимся на 3
}