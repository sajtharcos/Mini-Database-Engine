#include "minidb/Record.h"

#include <iostream>

int main() {
    const minidb::Record user1("USER001", "Alice", 25);
    const minidb::Record user2("USER002", "Bob", 36);

    user1.print();
    user2.print();

    return 0;
}
