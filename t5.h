#pragma once
#include <iostream>
#include <string>


class Fraction {
private:
    int numerator;
    int denominator;
    void simplify(); // упрощение дроби

public:
    // Конструкторы
    Fraction(int n = 0, int d = 1);

    // Получить строковое представление
    std::string toString() const;
   bool isError() const;
    // Операции с дробями
    Fraction sum(const Fraction& other) const;
    Fraction minus(const Fraction& other) const;
    Fraction multiply(const Fraction& other) const;
    Fraction div(const Fraction& other) const;

    // Операции с целым числом
    Fraction sum(int n) const;
    Fraction minus(int n) const;
    Fraction multiply(int n) const;
    Fraction div(int n) const;

    // Вывод
    void print() const;

    // Ввод
    void inputKeyboard();
    void inputFile(std::istream& file);
    void generateRandom();
};
