#ifndef TASKS_H
#define TASKS_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>


class Name {
private:
    std::string lastName;
    std::string firstName;
    std::string middleName;

public:
    Name(const std::string& last = "", const std::string& first = "", const std::string& middle = "")
        : lastName(last), firstName(first), middleName(middle) {
    }

    void print() const;

    void inputKeyboard();
    void inputFile(std::ifstream& file);
    void generateRandom();
};
///////////
class House {
private:
    int floors;
    std::string floorWord(int n) const;

public:
    House(int f = 1);

    void print() const;

    void inputKeyboard();
    void inputFile(std::ifstream& file);
    void generateRandom();
};


#endif
