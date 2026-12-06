// Minimal, dependency-free unit tests for minidb::Record.
// Run them with: ctest --test-dir build --output-on-failure

#include "minidb/Record.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& description) {
    if (condition) {
        std::cout << "[PASS] " << description << '\n';
    } else {
        std::cout << "[FAIL] " << description << '\n';
        ++failures;
    }
}

template <typename Func> bool throwsInvalidArgument(Func&& func) {
    try {
        func();
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

} // namespace

int main() {
    using minidb::Record;

    const Record alice("USER001", "Alice", 25);
    check(alice.getId() == "USER001", "getId returns the id");
    check(alice.getName() == "Alice", "getName returns the name");
    check(alice.getAge() == 25, "getAge returns the age");

    std::ostringstream out;
    alice.print(out);
    check(out.str() == "ID: USER001 | name: Alice | age: 25", "print(ostream) formats the record");

    std::ostringstream streamed;
    streamed << alice;
    check(streamed.str() == out.str(), "operator<< matches print()");

    check(alice == Record("USER001", "Alice", 25), "equal records compare equal");
    check(alice != Record("USER002", "Alice", 25), "different records compare unequal");

    check(throwsInvalidArgument([] { Record("", "Nobody", 1); }), "empty id is rejected");
    check(throwsInvalidArgument([] { Record("USER003", "Neg", -1); }), "negative age is rejected");

    if (failures != 0) {
        std::cout << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "All tests passed\n";
    return 0;
}
