#include "Record.h"
#include <iostream>

Record::Record(std::string id, std::string name, int age)
: id(id), name(name), age(age)
{
}

std::string Record::getId() const {
    return id;
}

const std::string &Record::getName() const {
    return name;
}

int Record::getAge() const {
    return age;
}

void Record::print() const {
    std::cout << "ID: " << id
              << " | name: " << name
              << " | age: " << age
              << std::endl;
}
