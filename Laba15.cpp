#include "t.h"
#include "t2.h"
#include "t3.h"
#include "t4.h"
#include "t5.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <locale>

void menuName() {
    using namespace std;
    Name obj;
    int method;
    cout << "\nВыберите способ ввода для Имен:\n1. Клавиатура\n2. Файл\n3. Генерация\nВыбор: ";
    while (!(cin >> method) || method < 1 || method > 3) {
        cout << "Ошибка! Введите 1, 2 или 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    switch (method) {
    case 1:
        obj.inputKeyboard();
        break;
    case 2: {
        ifstream file("names.txt");
        if (file.is_open()) obj.inputFile(file);
        else cout << "Файл names.txt не найден!\n";
        break;
    }
    case 3:
        obj.generateRandom();
        break;
    }
    obj.print();
}

void menuHouse() {
    using namespace std;
    House obj;
    int method;
    cout << "\nВыберите способ ввода для Домов:\n1. Клавиатура\n2. Файл\n3. Генерация\nВыбор: ";
    while (!(cin >> method) || method < 1 || method > 3) {
        cout << "Ошибка! Введите 1, 2 или 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    switch (method) {
    case 1:
        obj.inputKeyboard();
        break;
    case 2: {
        ifstream file("houses.txt");
        if (file.is_open()) obj.inputFile(file);
        else cout << "Файл houses.txt не найден!\n";
        break;
    }
    case 3:
        obj.generateRandom();
        break;
    }
    obj.print();
}

void menuTask2() {
    using namespace std;
    int choice;

    do {
        cout << "\n=== Сотрудники и отделы ===\n";
        cout << "1. Ввод с клавиатуры\n";
        cout << "2. Ввод из файла\n";
        cout << "3. Генерация\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        choice = inputChoice(0, 3);

        switch (choice) {
        case 1:
      
            inputKeyboard();
            break;
        case 2:
            inputFile();
            break;
        case 3:
            generateRandom();
            break;

        }

    } while (choice != 0);
}
void menuTask3() {
    using namespace std;
    int choice;
    do {
        cout << "\n=== Сотрудники и отделы ===\n";
        cout << "1. Ввод с клавиатуры\n2. Ввод из файла\n3. Генерация\n0. Выход\nВыбор: ";
        choice = inputChoice3(0, 3);
        switch (choice) {
        case 1: inputKeyboard3(); break;
        case 2: inputFile3(); break;
        case 3: generateRandom3(); break;
        }
    } while (choice != 0);
}
void menuTask4() {
    using namespace std;
    int choice;
    do {
        cout << "\n=== Создание имен ===\n";
        cout << "1. Ввод с клавиатуры\n2. Ввод из файла\n3. Генерация\n0. Выход\nВыбор: ";
        while (!(cin >> choice) || choice > 3) {
            cout << "Ошибка! Введите число от 0 до 3: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.
            ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1: inputKeyboard5(); break;
        case 2: inputFile5(); break;
        case 3: generateRandom5(); break;
        }
    } while (choice != 0);
}

void showExamples(const Fraction& f1, const Fraction& f2, const Fraction& f3) {
    using namespace std;

    cout << "\n=== Примеры использования методов ===\n";

    auto safePrint = [](const Fraction& r) {
        if (r.isError()) cout << "ОШИБКА";
        else r.print();
        };

    Fraction r1 = f1.sum(f2);
    cout << f1.toString() << " + " << f2.toString() << " = ";
    safePrint(r1);
    cout << "\n";

    Fraction r2 = f2.minus(f1);
    cout << f2.toString() << " - " << f1.toString() << " = ";
    safePrint(r2);
    cout << "\n";

    Fraction r3 = f1.multiply(f3);
    cout << f1.toString() << " * " << f3.toString() << " = ";
    safePrint(r3);
    cout << "\n";

    Fraction r4 = f3.div(f1);
    cout << f3.toString() << " / " << f1.toString() << " = ";
    safePrint(r4);
    cout << "\n";

    Fraction r5 = f1.sum(2);
    cout << f1.toString() << " + 2 = ";
    safePrint(r5);
    cout << "\n";

    Fraction r6 = f2.minus(1);
    cout << f2.toString() << " - 1 = ";
    safePrint(r6);
    cout << "\n";

    Fraction r7 = f3.multiply(3);
    cout << f3.toString() << " * 3 = ";
    safePrint(r7);
    cout << "\n";

    Fraction r8 = f3.div(2);
    cout << f3.toString() << " / 2 = ";
    safePrint(r8);
    cout << "\n";

    Fraction r9 = f1.sum(f2).div(f3).minus(5);
    cout << "f1.sum(f2).div(f3).minus(5) = ";
    safePrint(r9);
    cout << "\n";
}

void menuFraction() {
    using namespace std;
    int choice;
    Fraction f1, f2, f3;

    do {
        cout << "\n=== Работа с дробями ===\n";
        cout << "1. Ввод с клавиатуры\n2. Ввод из файла\n3. Генерация случайных дробей\n0. Выход\nВыбор: ";

        while (!(cin >> choice) || choice < 0 || choice > 3) {
            cout << "Ошибка! Введите число 0-3: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            cout << "Дробь 1:\n"; f1.inputKeyboard();
            cout << "Дробь 2:\n"; f2.inputKeyboard();
            cout << "Дробь 3:\n"; f3.inputKeyboard();
            showExamples(f1, f2, f3);
            break;
        case 2: {
            ifstream file("fractions.txt");
            if (!file.is_open()) { cout << "Файл fractions.txt не найден!\n"; break; }
            f1.inputFile(file); f2.inputFile(file); f3.inputFile(file);
            showExamples(f1, f2, f3);
            break;
        }
        case 3:
            f1.generateRandom(); f2.generateRandom(); f3.generateRandom();
            cout << "Сгенерированные дроби:\n";
            cout << "f1 = "; f1.print(); cout << "\n";
            cout << "f2 = "; f2.print(); cout << "\n";
            cout << "f3 = "; f3.print(); cout << "\n";
            showExamples(f1, f2, f3);
            break;
        }

    } while (choice != 0);
}

int main() {
    using namespace std;
    setlocale(LC_ALL, "RU");
    srand(time(0));
    int choice;
    do {
        cout << "\n=== Главное меню ===\n1. Задача 1 (Имена)\n2. Задача 1 (Дома) \n3. Задача 2 (Сотрудники отдела)\n4. Задача 3 (Сотрудники отдела)\n5. Задача 4 (Создание имен)\n6. Задача 5 (Дроби)\n0. Выход\nВыбор: ";
        while (!(cin >> choice)|| choice < 0 ||  choice > 6) {
            cout << "Ошибка! Введите 0, 1 или 6: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        switch (choice) {
        case 1:
            menuName();
            break;
        case 2:
            menuHouse();
            break;
        case 3:
            menuTask2();
            break;
        case 4:
            menuTask3();
            break;
        case 5:
            menuTask4();
            break;
        case 6:
            menuFraction();
            break;
        }

    } while (choice != 0);

    cout << "Выход из программы.\n";
    return 0;
}