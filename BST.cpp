#include "BST.h"

BST::BST() {
    m_root = nullptr;
}

BST::~BST() {
    clear(m_root);
}
//constructor then destructor respectively 

void BST::clear(Node* p) { //clears the tree 
    if (p == nullptr) {
        return;
    }

    clear(p->left);
    clear(p->right);

    delete p;
}
//////////////////////////////////////////////////
void BST::insert(int key) {
    m_root = insert(m_root, key);
}

BST::Node* BST::insert(Node* p, int key) { //insert a new key 
    if (p == nullptr) {
        return new Node(key);
    }
    if (key < p->key) {                 // goes thru left and right branches 
        p->left = insert(p->left, key); // until there is a spot for the new key
    }
    else if (key > p->key) {
        p->right = insert(p->right, key);
    }

    return p;
}
//////////////////////////////////////////////////

bool BST::contains(int key) const {
    return contains(m_root, key);
}

bool BST::contains(Node* p, int key) const { //search for a key 
    if (p == nullptr) {
        return false;
    }
    if (key == p->key) {    //compares key
        return true;
    }
    if (key < p->key) {     //when not found, move onto next key 
        return contains(p->left, key);
    }
    return contains(p->right, key);
}
//////////////////////////////////////////////////
BST::Node* BST::find_min(Node* p) { //finds left most key 
    while (p->left != nullptr) {
        p = p->left;
    }

    return p;
}
//////////////////////////////////////////////////
void BST::remove(int key) {
    m_root = remove(m_root, key);
}

BST::Node* BST::remove(Node* p, int key) {
    if (p == nullptr) {
        return nullptr;
    }

    if (key < p->key) {
        p->left = remove(p->left, key);
    }
    else if (key > p->key) {
        p->right = remove(p->right, key);
    }                                       // goes through left and right  
    else {                                  // branches to search for key    

        // Case 1 and 2: No left child
        if (p->left == nullptr) {
            Node* temp = p->right;
            delete p;
            return temp;
        }

        // Case 2: No right child
        if (p->right == nullptr) {
            Node* temp = p->left;
            delete p;
            return temp;
        }

        // Case 3: Two children
        Node* temp = find_min(p->right);

        p->key = temp->key;

        p->right = remove(p->right, temp->key);
    }

    return p;
}

void BST::inorder() const {
    inorder(m_root);
    std::cout << std::endl;
}
////////////////////////////////////
void BST::inorder(Node* p) const { //prints all keys in in-order
    if (p == nullptr) {
        return;
    }

    inorder(p->left);

    std::cout << p->key << " ";

    inorder(p->right);
}