#include "t2.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <limits>
#include <cstdlib>

using namespace std;

bool isValidName(const string& s) {
    if (s.empty()) return false;
    for (char c : s)
        if (isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

string inputNameSafe(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);

        if (!isValidName(s))
            cout << "Ошибка! Строка не должна быть пустой и содержать цифры.\n";
        else
            return s;
    }
}

int inputChoice(int min, int max) {
    int x;
    while (true) {
        if (!(cin >> x) || x < min || x > max) {
            cout << "Ошибка! Введите число от " << min << " до " << max << ": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
    }
}

Department::Department(const string& n) : name(n), boss(nullptr) {} //конструктор

void Department::setBoss(Employee* b) { //указатель на начальника
    boss = b;
}

string Department::getName() const { //название отдела
    return name;
}

Employee* Department::getBoss() const {
    return boss;
}

Employee::Employee(const string& n, Department* d) //конструктор
    : name(n), dept(d) {
}

string Employee::getName() const { //хранение имени сотрудника
    return name;
}

void Employee::setDepartment(Department* d) { //указатель на его отдел
    dept = d;
}

void Employee::print() const {
    if (!dept) {
        cout << name << " без отдела\n";
        return;
    }

    if (dept->getBoss() == this) {
        cout << name << " начальник отдела " << dept->getName() << endl;
    }
    else {
        cout << name << " работает в отделе " << dept->getName()
            << ", начальник которого "
            << (dept->getBoss() ? dept->getBoss()->getName() : "не назначен")
            << endl;
    }
}

void inputKeyboard() {
    using namespace std;

    cout << "\n=== Ввод с клавиатуры ===\n";

    string depName = inputNameSafe("Введите название отдела: ");
    Department dept(depName);

    int count;
    cout << "Сколько сотрудников хотите ввести? ";
    while (!(cin >> count) || count <= 0) {
        cout << "Ошибка! Введите число > 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Employee> employees;

    // Ввод сотрудников
    for (int i = 0; i < count; i++) {
        cout << "\nСотрудник #" << i + 1 << endl;
        string name = inputNameSafe("Введите имя: ");
        employees.push_back(Employee(name, &dept));
    }

    // Выбор начальника
    cout << "\nВыберите номер начальника (1 - " << count << "): ";
    int bossIndex;
    while (!(cin >> bossIndex) || bossIndex < 1 || bossIndex > count) {
        cout << "Ошибка! Введите число от 1 до " << count << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    dept.setBoss(&employees[bossIndex - 1]);

    // Вывод
    cout << "\nРезультат:\n";
    for (const auto& emp : employees) {
        emp.print();
    }
}

void inputFile() {
    using namespace std;

    ifstream file("employees.txt");
    if (!file.is_open()) {
        cout << "Ошибка: файл employees.txt не найден!\n";
        return;
    }

    string depName;
    getline(file, depName);

    int count;
    file >> count;
    file.ignore();

    if (count <= 0) {
        cout << "Ошибка: некорректное количество сотрудников!\n";
        return;
    }

    Department dept(depName);
    vector<Employee> employees;

    for (int i = 0; i < count; i++) {
        string name;
        getline(file, name);

        if (!isValidName(name)) {
            cout << "Ошибка в файле!\n";
            return;
        }

        employees.push_back(Employee(name, &dept));
    }

    int bossIndex;
    file >> bossIndex;

    if (bossIndex < 1 || bossIndex > count) {
        cout << "Ошибка: неверный индекс начальника!\n";
        return;
    }

    dept.setBoss(&employees[bossIndex - 1]);

    cout << "\nДанные из файла:\n";
    for (const auto& emp : employees) {
        emp.print();
    }
}

void generateRandom() {
    using namespace std;

    vector<string> names = { "Петров", "Козлов", "Сидоров", "Иванов", "Смирнов" };
    vector<string> deps = { "IT", "HR", "Finance" };

    Department dept(deps[rand() % deps.size()]);

    int count = rand() % 5 + 3; // от 3 до 7 сотрудников
    vector<Employee> employees;

    for (int i = 0; i < count; i++) {
        employees.push_back(Employee(names[rand() % names.size()], &dept));
    }

    int bossIndex = rand() % count;
    dept.setBoss(&employees[bossIndex]);

    cout << "\nСлучайные данные:\n";
    for (const auto& emp : employees) {
        emp.print();
    }
}