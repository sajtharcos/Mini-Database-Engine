#pragma once

#include <string>


class Record {
private:
    std::string id;
    std::string name;
    int age;

public:
    Record(std::string id, std::string name, int age);

    std::string getId() const;
    const std::string& getName() const;
    int getAge() const;

    void print() const;
};