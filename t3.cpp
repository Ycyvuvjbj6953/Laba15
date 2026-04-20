#include "t3.h"
#include <fstream>
#include <limits>
#include <cstdlib>
#include <ctime>


bool isValidName3(const std::string& s) { //проверка что строка не пустая и не содержит цифр
    if (s.empty()) return false;
    for (char c : s) if (isdigit(c)) return false;
    return true;
}

std::string inputNameSafe3(const std::string& prompt) { //повтор запроса если был некорректный ввод
    using namespace std;
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!isValidName3(s))
            cout << "Ошибка! Имя не должно содержать цифры и быть пустым.\n";
        else
            return s;
    }
}

int inputChoice3(int min, int max) { //безопасный ввод числа
    using namespace std;
    int x;
    while (true) {
        if (!(cin >> x)|| x > max) {///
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

Department3::Department3(const std::string& n) : 
    name3(n), boss3(nullptr) {}
void Department3::addEmployee3(Employee3* e) { 
    employees3.push_back(e);
}
void Department3::setBoss3(Employee3* b) {
    boss3 = b; 
}
std::string Department3::getName3() const {
    return name3; 
}
Employee3* Department3::getBoss3() const {
    return boss3;
}
const std::vector<Employee3*>& Department3::getEmployees3() const { 
    return employees3;
}

Employee3::Employee3(const std::string& n, Department3* d) : name3(n), dept3(d) {
    if (dept3) dept3->addEmployee3(this);
}
std::string Employee3::getName3() const { return name3; }
void Employee3::setDepartment3(Department3* d) {
    dept3 = d;
    if (dept3) dept3->addEmployee3(this);
}

void Employee3::print3() const {
    using namespace std;
    if (!dept3) { cout << name3 << " без отдела\n"; return; }
    if (dept3->getBoss3() == this)
        cout << name3 << " начальник отдела " << dept3->getName3() << endl;
    else
        cout << name3 << " работает в отделе " << dept3->getName3()
        << ", начальник которого "
        << (dept3->getBoss3() ? dept3->getBoss3()->getName3() : "не назначен")
        << endl;
}

void Employee3::printColleagues3() const { //вывод всех струдников отдела, включая себя и начальника
    using namespace std;
    if (!dept3) { cout << name3 << " не имеет отдела\n"; return; }
    cout << "Все сотрудники отдела " << dept3->getName3() << ": ";
    for (auto e : dept3->getEmployees3()) {
        cout << e->getName3();
        if (e != dept3->getEmployees3().back()) cout << ", ";
    }
    cout << endl;
}

void chooseEmployeeAndShowColleagues(const std::vector<Employee3*>& employees) {
    using namespace std;

    cout << "\nВыберите сотрудника:\n";
    for (size_t i = 0; i < employees.size(); i++) {
        cout << i + 1 << ". " << employees[i]->getName3() << endl;
    }

    int choice;
    while (!(cin >> choice) || choice < 1 || choice > employees.size()) {
        cout << "Ошибка! Введите номер сотрудника: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "\nСотрудники этого отдела:\n";
    for (auto emp : employees) {
        emp->print3();
    }
}


void inputKeyboard3() {
    using namespace std;

    cout << "\n=== Ввод с клавиатуры ===\n";

    // Название отдела
    string depName3 = inputNameSafe3("Введите название отдела: ");
    Department3 dept3(depName3);

    // Количество сотрудников
    int count;
    cout << "Сколько сотрудников хотите ввести? ";
    while (!(cin >> count) || count <= 0) {
        cout << "Ошибка! Введите число > 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Employee3*> employees;

    // Ввод сотрудников
    for (int i = 0; i < count; i++) {
        cout << "\nСотрудник #" << i + 1 << endl;

        string name = inputNameSafe3("Введите имя: ");
        employees.push_back(new Employee3(name, &dept3));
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

    dept3.setBoss3(employees[bossIndex - 1]);

    // Вывод всех сотрудников
    cout << "\nСотрудники отдела:\n";
    for (auto emp : employees) {
        emp->print3();
    }

    // Выбор сотрудника  вывод всего отдела
    chooseEmployeeAndShowColleagues(employees);

    // Очистка памяти
    for (auto emp : employees) {
        delete emp;
    }
}

void inputFile3() {
    using namespace std;

    ifstream file("t3.txt");
    if (!file.is_open()) {
        cout << "Ошибка: файл employees.txt не найден!\n";
        return;
    }

    string depName3;
    getline(file, depName3);

    int count;
    file >> count;
    file.ignore();

    if (count <= 0) {
        cout << "Ошибка: некорректное количество сотрудников!\n";
        return;
    }

    Department3 dept3(depName3);
    vector<Employee3*> employees;

    // ввод сотрудников
    for (int i = 0; i < count; i++) {
        string name;
        getline(file, name);

        if (!isValidName3(name)) {
            cout << "Ошибка в файле!\n";
            return;
        }

        employees.push_back(new Employee3(name, &dept3));
    }

    int bossIndex;
    file >> bossIndex;

    if (bossIndex < 1 || bossIndex > count) {
        cout << "Ошибка: неверный индекс начальника!\n";
        return;
    }

    dept3.setBoss3(employees[bossIndex - 1]);

    // вывод всех сотрудников
    cout << "\nСотрудники отдела:\n";
    for (auto emp : employees) {
        emp->print3();
    }

    // выбор сотрудника и вывод коллег
    chooseEmployeeAndShowColleagues(employees);

    // очистка памяти
    for (auto emp : employees) {
        delete emp;
    }
}


void generateRandom3() {
    using namespace std;

    vector<string> names = { "Петров", "Козлов", "Сидоров", "Иванов", "Смирнов" };
    vector<string> deps = { "IT", "HR", "Finance" };

    Department3 dept3(deps[rand() % deps.size()]);

    int count = rand() % 5 + 3; // 3–7 сотрудников
    vector<Employee3*> employees;

    for (int i = 0; i < count; i++) {
        employees.push_back(new Employee3(names[rand() % names.size()], &dept3));
    }

    int bossIndex = rand() % count;
    dept3.setBoss3(employees[bossIndex]);

    cout << "\nСлучайные сотрудники:\n";
    for (auto emp : employees) {
        emp->print3();
    }

    chooseEmployeeAndShowColleagues(employees);

    for (auto emp : employees) {
        delete emp;
    }
}



