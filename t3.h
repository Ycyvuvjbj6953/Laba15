#ifndef T3_H
#define T3_H

#include <iostream>
#include <string>
#include <vector>

class Employee3;

class Department3 {
private:
    std::string name3;
    Employee3* boss3;
    std::vector<Employee3*> employees3;

public:
    Department3(const std::string& n = "IT");

    void addEmployee3(Employee3* e);
    void setBoss3(Employee3* b);

    std::string getName3() const;
    Employee3* getBoss3() const;
    const std::vector<Employee3*>& getEmployees3() const;
};

class Employee3 {
private:
    std::string name3;
    Department3* dept3;

public:
    Employee3(const std::string& n = "", Department3* d = nullptr);

    std::string getName3() const;
    void setDepartment3(Department3* d);

    void print3() const;
    void printColleagues3() const;
};

bool isValidName3(const std::string& s);
std::string inputNameSafe3(const std::string& prompt);
int inputChoice3(int min, int max);
void inputKeyboard3();
void inputFile3();
void generateRandom3();


#endif