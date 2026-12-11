#include "BST.h"

int main() {

    BST tree;

    tree.insert(50);
    tree.insert(20);
    tree.insert(80);
    tree.insert(10);
    tree.insert(30);
    tree.insert(60);
    tree.insert(90);

    tree.inorder();


    std::cout << "Contains 30: "
              << tree.contains(30) << std::endl;

    tree.remove(20);

    tree.inorder();

    return 0;
}
//turn into user input later