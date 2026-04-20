#pragma once
#ifndef T4_H
#define T4_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Name5 {
private:
    string firstName5;
    string lastName5;
    string patronymic5;

public:
    // Конструкторы
    Name5(const string& f);
    Name5(const string& f, const string& l);
    Name5(const string& f, const string& l, const string& p);

    void print5() const;
};

// Проверка ввода
bool isValidName5(const string& s);
string inputNameSafe5(const string& prompt);

// Способы создания
void inputKeyboard5();
void inputFile5();
void generateRandom5();

// Меню задачи
void menuTask5();

#endif