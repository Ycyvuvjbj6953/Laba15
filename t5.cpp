#include "t5.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>

int gcd(int a, int b) { //функция нод
    return b == 0 ? abs(a) : gcd(b, a % b);
}

void Fraction::simplify() {
    using namespace std;
    if (denominator == 0) { //уже ошибка
        return;
    }
    if (numerator == 0) {
        denominator == 1;
        return;
    }
    int g = gcd(numerator, denominator); //сокращение дроби
    numerator /= g;
    denominator /= g;
    if (denominator < 0) { //делает знаменатель положительным(минус меняет местами)
        numerator = -numerator;
        denominator = -denominator;
    }
}

bool Fraction::isError() const {
    return denominator == 0;
}

Fraction::Fraction(int n, int d) : numerator(n), denominator(d) {
    if (d == 0) {
        numerator = 0;
        denominator = 0; // состояние ошибки
        return;
    }
    simplify();
}

std::string Fraction::toString() const {
    if (isError()) return "ERROR";
    return std::to_string(numerator) + "/" + std::to_string(denominator);
}

void Fraction::print() const {
    if (isError()) {
        std::cout << "Ошибка (неверная дробь)";
        return;
    }
    std::cout << toString();
}


Fraction Fraction::sum(const Fraction& other) const {
    if (isError() || other.isError())
        return Fraction(0, 0);

    return Fraction(
        numerator * other.denominator + other.numerator * denominator,
        denominator * other.denominator
    );
}

Fraction Fraction::minus(const Fraction& other) const {
    if (isError() || other.isError())
        return Fraction(0, 0);

    return Fraction(
        numerator * other.denominator - other.numerator * denominator,
        denominator * other.denominator
    );
}

Fraction Fraction::multiply(const Fraction& other) const {
    if (isError() || other.isError())
        return Fraction(0, 0);

    return Fraction(numerator * other.numerator,
        denominator * other.denominator);
}

Fraction Fraction::div(const Fraction& other) const {
    if (isError() || other.isError() || other.numerator == 0)
        return Fraction(0, 0);

    return Fraction(numerator * other.denominator,
        denominator * other.numerator);
}

Fraction Fraction::sum(int n) const {
    if (isError()) return Fraction(0, 0);
    return Fraction(numerator + n * denominator, denominator);
}
Fraction Fraction::minus(int n) const {
    if (isError()) return Fraction(0, 0);
    return Fraction(numerator - n * denominator, denominator);
}

Fraction Fraction::multiply(int n) const {
    if (isError()) return Fraction(0, 0);
    return Fraction(numerator * n, denominator);
}
Fraction Fraction::div(int n) const {
    if (isError() || n == 0)
        return Fraction(0, 0);

    return Fraction(numerator, denominator * n);
}

void Fraction::inputKeyboard() {
    using namespace std;

    cout << "Введите числитель: ";
    while (!(cin >> numerator)) {
        cout << "Ошибка! Введите целое число: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Введите знаменатель (не 0): ";
    while (!(cin >> denominator)) {
        cout << "Ошибка! Введите целое число: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (denominator == 0) {
        numerator = 0;
        denominator = 0;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    simplify();
}
void Fraction::inputFile(std::istream& file) {
    file >> numerator >> denominator;

    if (!file || denominator == 0) {
        numerator = 0;
        denominator = 0;
        return;
    }

    simplify();
}

void Fraction::generateRandom() {
    numerator = rand() % 20 - 10;
    denominator = rand() % 19 + 1;
    simplify();
}
