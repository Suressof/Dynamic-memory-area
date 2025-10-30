#ifndef MYSTRING_H
#define MYSTRING_H

#include <iostream>

class MyString {
private:
    char* str;
    int length;

public:
    // Конструкторы
    MyString();
    MyString(const char* s);
    MyString(const MyString& other);

    // Деструктор
    ~MyString();

    // Методы
    void set();
    void update();
    void print() const;

    int getLength() const { return length; }

private:
    void allocateMemory(int size);
    void copyString(const char* source);
    bool isDigit(char c) const;
    bool isDivisibleByThree(char c) const;
};

#endif