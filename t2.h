#ifndef T2_H
#define T2_H

#include <iostream>
#include <string>


class Employee; //сотрудник, у которого есть имя и ссылка на отдел
class Department { //отдел, у которого есть название и начальник
private:
    std::string name;
    Employee* boss;

public:
    Department(const std::string& n = "IT");

    void setBoss(Employee* b);

    std::string getName() const;
    Employee* getBoss() const;
};


class Employee {
private:
    std::string name;
    Department* dept;

public:
    Employee(const std::string& n = "", Department* d = nullptr);

    std::string getName() const;
    void setDepartment(Department* d);

    void print() const;
};


bool isValidName(const std::string& s);
std::string inputNameSafe(const std::string& prompt);
int inputChoice(int min, int max);
void inputKeyboard();
void inputFile();
void generateRandom();
void menuTask2();

#endif