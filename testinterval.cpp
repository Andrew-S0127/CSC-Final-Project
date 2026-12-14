#include "interval.h"

int main() {

    // Test 1: Left rotation
    interval a;

    a.insert(10, 15);
    a.insert(20, 25);

    std::cout << "Test 1: Left rotation" << std::endl;
    a.inorder();
    std::cout << "Height: " << a.height() << "\n\n";


    // Test 2: Right rotation
    interval b;

    b.insert(30, 35);
    b.insert(20, 25);
    b.insert(10, 15);

    std::cout << "Test 2: Right rotation" << std::endl;
    b.inorder();
    std::cout << "Height: " << b.height() << "\n\n";


    // Test 3: Color flipping
    interval c;

    c.insert(20, 25);
    c.insert(10, 15);
    c.insert(30, 35);

    std::cout << "Test 3: Color flipping" << std::endl;
    c.inorder();
    std::cout << "Height: " << c.height() << "\n\n";


    // Test 4: Ascending insertion
    interval d;

    for (int i = 10; i <= 70; i += 10) {
        d.insert(i, i + 5);
    }

    std::cout << "Test 4: Ascending insertion" << std::endl;
    d.inorder();
    std::cout << "Height: " << d.height() << "\n\n";


    // Test 5: Descending insertion
    interval e;

    for (int i = 70; i >= 10; i -= 10) {
        e.insert(i, i + 5);
    }

    std::cout << "Test 5: Descending insertion" << std::endl;
    e.inorder();
    std::cout << "Height: " << e.height() << "\n\n";

    return 0;
}