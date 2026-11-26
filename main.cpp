#include "Record.h"


int main() {
    Record user1("USER001", "Alice", 25 );
    Record user2("USER002", "Bob", 36 );

    user1.print();
    user2.print();

    return 0;


}