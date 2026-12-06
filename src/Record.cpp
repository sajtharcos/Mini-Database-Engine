#include "minidb/Record.h"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace minidb {

Record::Record(std::string id, std::string name, int age)
    : id_(std::move(id)), name_(std::move(name)), age_(age) {
    if (id_.empty()) {
        throw std::invalid_argument("Record id must not be empty");
    }
    if (age_ < 0) {
        throw std::invalid_argument("Record age must not be negative");
    }
}

const std::string& Record::getId() const noexcept {
    return id_;
}

const std::string& Record::getName() const noexcept {
    return name_;
}

int Record::getAge() const noexcept {
    return age_;
}

void Record::print(std::ostream& out) const {
    out << "ID: " << id_ << " | name: " << name_ << " | age: " << age_;
}

void Record::print() const {
    print(std::cout);
    std::cout << '\n';
}

std::ostream& operator<<(std::ostream& out, const Record& record) {
    record.print(out);
    return out;
}

} // namespace minidb
