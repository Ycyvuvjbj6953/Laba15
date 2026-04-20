#include "t.h"
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iostream>


void Name::print() const { //собирает строку ФИО, если какого-то поля нет - оно не выводится
    using namespace std;
    string fullName;
    if (!lastName.empty()) fullName += lastName;
    if (!firstName.empty()) fullName += (fullName.empty() ? "" : " ") + firstName; //если это первого слово - без пробела, иначе добавляется пробел
    if (!middleName.empty()) fullName += (fullName.empty() ? "" : " ") + middleName;
    cout << fullName << endl;
}

void Name::inputKeyboard() {
    using namespace std;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Введите фамилию (Enter для пропуска): ";
    getline(cin, lastName);

    while (true) {
        cout << "Введите имя (обязательно): ";
        getline(cin, firstName);

        if (firstName.empty()) {
            cout << "Ошибка! Имя не может быть пустым.\n";
            continue;
        }

        bool valid = true;
        for (char c : firstName) {
            if (isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Ошибка! Имя не должно содержать цифры.\n";
        }
        else {
            break;
        }
    }

    cout << "Введите отчество (Enter для пропуска): ";
    getline(cin, middleName);
}

void Name::inputFile(std::ifstream& file) {
    using namespace std;

    getline(file, lastName);
    getline(file, firstName);
    getline(file, middleName);

    // проверка имени
    if (firstName.empty()) {
        cout << "Ошибка: имя в файле не может быть пустым!\n";
        firstName = "Имя_по_умолчанию";
    }

    for (char c : firstName) {
        if (isdigit(static_cast<unsigned char>(c))) {
            cout << "Ошибка: имя содержит цифры! Исправлено.\n";
            firstName = "Имя_по_умолчанию";
            break;
        }
    }
}
void Name::generateRandom() {
    using namespace std;

    vector<string> firstNames = { "Иван", "Александр", "Владимир", "Клеопатра", "Мария" };
    vector<string> lastNames = { "Иванов", "Пушкин", "Маяковский", "Смирнова", "" };
    vector<string> middleNames = { "Иванович", "Сергеевич", "Петрович", "", "Александровна" };

    firstName = firstNames[rand() % firstNames.size()]; // всегда есть
    lastName = lastNames[rand() % lastNames.size()];
    middleName = middleNames[rand() % middleNames.size()];
}
//////////////////////////////

House::House(int f) { //если этажей меньше 1 ставим 1(защита от неправильных данных)
    floors = (f < 1) ? 1 : f;
}

std::string House::floorWord(int n) const {
    if (n % 10 == 1 && n % 100 != 11) { //если число заканчивается на 1 но не равно 11
        return "этажом";
    }
    else return "этажами";
}

void House::print() const {
    using namespace std;
    cout << "Дом с " << floors << " " << floorWord(floors) << endl;
}

void House::inputKeyboard() {
    using namespace std;
    int f;
    while (true) {
        cout << "Введите количество этажей: ";
        if (!(cin >> f) || f < 1) {
            cout << "Ошибка! Введите целое число >= 1.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else break;
    }
    floors = f;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void House::inputFile(std::ifstream& file) {
    using namespace std;
    file >> floors;
    if (floors < 1) floors = 1;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
}

void House::generateRandom() {
    floors = rand() % 50 + 1;
}



