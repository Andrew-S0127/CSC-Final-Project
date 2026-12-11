//Due to the similarities between a BST, LLRB, and Interval tree, 
//this will be the basis of our self-balacning interval tree. 
#ifndef BST_H
#define BST_H

#include <iostream>

class BST {
private:

    struct Node {
        int key;
        Node* left;
        Node* right;

        Node(int k) {
            key = k;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* m_root;
    Node* insert(Node* p, int key);
    Node* remove(Node* p, int key);
    Node* find_min(Node* p);

    bool contains(Node* p, int key) const;
    
    void inorder(Node* p) const;
    void clear(Node* p);

public:

    BST();
    ~BST();

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(int key);
    void remove(int key);

    bool contains(int key) const;
    bool empty() const;
    void inorder() const;
};

#endif