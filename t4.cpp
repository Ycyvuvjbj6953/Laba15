#include "t4.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>

bool isValidName5(const std::string& s, bool mandatory = true) {
    using namespace std;
    if (mandatory && s.empty()) return false;
    for (char c : s)
        if (!isalpha(static_cast<unsigned char>(c))) return false;
    return true;
}

std::string inputNameSafe5(const std::string& prompt, bool mandatory = false) {
    using namespace std;

    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!isValidName5(s, mandatory)) {
            if (mandatory) cout << "Ошибка! Имя обязательно и должно содержать только буквы.\n";
            else cout << "Ошибка! Можно вводить только буквы или оставить пустым.\n";
        }
        else return s;
    }
}

Name5::Name5(const std::string& f) : 
    firstName5(f), lastName5(""), patronymic5("")
{}
Name5::Name5(const std::string& f, const std::string& l) :
    firstName5(f), lastName5(l), patronymic5("") 
{}
Name5::Name5(const std::string& f, const std::string& l, const std::string& p) :
    firstName5(f), lastName5(l), patronymic5(p) 
{}

void Name5::print5() const { //вывод
    using namespace std;
    string fullName = firstName5; // сначала имя
    if (!lastName5.empty()) fullName += " " + lastName5;      // потом фамилия
    if (!patronymic5.empty()) fullName += " " + patronymic5;  // потом отчество
    cout << fullName << endl;
}

void inputKeyboard5() {
    using namespace std;
    int count;
    cout << "Сколько имен вы хотите создать? ";
    while (!(cin >> count) || count <= 0) {
        cout << "Ошибка! Введите число > 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистка буфера

    for (int i = 0; i < count; i++) {
        cout << "\n=== Создание имени #" << i + 1 << " ===\n";
        string f = inputNameSafe5("Введите имя (обязательное): ", true);
        string l = inputNameSafe5("Введите фамилию (необязательно, Enter для пропуска): ", false);
        string p = inputNameSafe5("Введите отчество (необязательно, Enter для пропуска): ", false);
        Name5 n(f, l, p);
        n.print5();
    }
}

void inputFile5() {
    using namespace std;
    ifstream file("names.txt");
    if (!file.is_open()) {
        cout << "Ошибка: файл names.txt не найден!\n";
        return;
    }

    int count;
    cout << "Сколько имен прочитать из файла? ";
    while (!(cin >> count) || count <= 0) {
        cout << "Ошибка! Введите число > 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; i++) {
        string f, l, p;
        if (!getline(file, f)) break; // имя
        if (!isValidName5(f, true)) { cout << "Ошибка в файле: имя обязательно!\n"; continue; }

        if (!getline(file, l)) l = ""; // фамилия
        if (!isValidName5(l, false)) { cout << "Ошибка в файле: фамилия некорректна!\n"; l = ""; }

        if (!getline(file, p)) p = ""; // отчество
        if (!isValidName5(p, false)) { cout << "Ошибка в файле: отчество некорректно!\n"; p = ""; }

        Name5 n(f, l, p);
        n.print5();
    }
}

void generateRandom5() {
    using namespace std;
    vector<string> firstNames = { "Клеопатра", "Александр", "Владимир", "Христофор", ""};
    vector<string> lastNames = { "Пушкин", "Маяковский", "Бонифатьевич", "" };
    vector<string> patronymics = { "Сергеевич", "" };

    int count;
    cout << "Сколько имен хотите сгенерировать? ";
    while (!(cin >> count) || count <= 0) {
        cout << "Ошибка! Введите число > 0: ";
        cin.clear();
        cin.ignore(numeric_limits < streamsize >::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; i++) {
        string f = firstNames[rand() % firstNames.size()];
        string l = lastNames[rand() % lastNames.size()];
        string p = patronymics[rand() % patronymics.size()];
        Name5 n(f, l, p);
        n.print5();
    }
}