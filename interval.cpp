#include "interval.h"

interval::interval() {
    m_root = nullptr;
}

interval::~interval() {
    clear(m_root);
}
//constructor then destructor respectively 

void interval::clear(Node* p) { //clears the tree 
    if (p == nullptr) {
        return;
    }

    clear(p->left);
    clear(p->right);

    delete p;
}
//////////////////////////////////////////////////
void interval::insert(int start, int end) {
    m_root = insert(m_root, start, end );
     m_root->red = false;
}

interval::Node* interval::insert(Node* p, int start, int end) { //insert a new interval 
    if (p == nullptr) {
        return new Node(start, end);
    }
    // similar to BST insert, but now compares to start
    //  time and end time rather than one key
    // in a tree, with identical start times, take the 
    // end time to determine placement
    if (start < p->start ||
        (start == p->start && end < p->end)) {

        p->left = insert(p->left, start, end);
    }
    else if (start > p->start ||
             (start == p->start && end > p->end)) {

        p->right = insert(p->right, start, end);
    }

     
    // LLRB balancing
    // Rule 1: Fix right-leaning red link
    if (is_red(p->right) && !is_red(p->left)) {
        p = rotate_left(p);
    }

    // Rule 2: Fix consecutive left red links
    if (is_red(p->left) && is_red(p->left->left)) {
        p = rotate_right(p);
    }

    // Rule 3: Fix two red children
    if (is_red(p->left) && is_red(p->right)) {
        flip_colors(p);
    }
    return p;
}
//////////////////////////////////////////////////

bool interval::contains(int start, int end ) const {
    return contains(m_root, start, end);
}

bool interval::contains(Node* p, int start, int end) const { //search for an interval 
   if (p == nullptr) {
        return false;
    }
    // prunes thru tree like a BST but compares with start and end instead of one key
    if (start == p->start && end == p->end) {
        return true;
    }

    if (start < p->start ||
        (start == p->start && end < p->end)) {

        return contains(p->left, start, end);
    }

    return contains(p->right, start, end);
}
//////////////////////////////////////////////////
interval::Node* interval::find_min(Node* p) { //finds left most key 
    while (p->left != nullptr) {
        p = p->left;
    }

    return p;
}
//////////////////////////////////////////////////
void interval::remove(int start, int end) {
    // Make sure the interval exists
    if (!contains(start, end)) {
        return;
    }

    // Temporarily make the root red if both children are black
    if (!is_red(m_root->left) &&
        !is_red(m_root->right)) {

        m_root->red = true;
    }

    m_root = remove(m_root, start, end);

    // Make the root black again
    if (m_root != nullptr) {
        m_root->red = false;
    }
}

interval::Node* interval::remove(Node* p, int start, int end) {

    // Search the left subtree
    if (start < p->start ||
        (start == p->start && end < p->end)) {

        if (!is_red(p->left) &&
            !is_red(p->left->left)) {

            p = move_red_left(p);
        }

        p->left = remove(p->left, start, end);
    }

    else {

        // Prepare for deletion on the right side
        if (is_red(p->left)) {
            p = rotate_right(p);
        }

        // no right child
        if (start == p->start &&
            end == p->end &&
            p->right == nullptr) {

            delete p;
            return nullptr;
        }

        // Prepare the right subtree for deletion
        if (!is_red(p->right) &&
            !is_red(p->right->left)) {

            p = move_red_right(p);
        }

        // Target found
        if (start == p->start && end == p->end) {

            Node* temp = find_min(p->right);

            p->start = temp->start;
            p->end = temp->end;

            p->right = remove_min(p->right);
        }

        // Continue searching right
        else {
            p->right = remove(p->right, start, end);
        }
    }

    return balance(p);
}

void interval::inorder() const {
    inorder(m_root);
    std::cout << std::endl;
}
////////////////////////////////////
void interval::inorder(Node* p) const { //prints all keys in in-order
    if (p == nullptr) {
        return;
    }

    inorder(p->left);

    std::cout << "[" << p->start << ", "
              << p->end << ") ";

    inorder(p->right);

    
}

int interval::height() const {
    return height(m_root);
}

int interval::height(Node* p) const {
    if (p == nullptr) {
        return -1;
    }

    return 1 + std::max(height(p->left), height(p->right));
                       
}

bool interval::empty() const {
    return m_root == nullptr;
}


bool interval::is_red(Node* p) {
    if (p == nullptr) {
        return false;
    }

    return p->red;
}

//LLRB balancing taken from lecture
interval::Node* interval::rotate_left(Node* p) {
    Node* x = p->right;

    p->right = x->left;
    x->left = p;

    x->red = p->red;
    p->red = true;

    return x;
}

interval::Node* interval::rotate_right(Node* p) {
    Node* x = p->left;

    p->left = x->right;
    x->right = p;

    x->red = p->red;
    p->red = true;

    return x;
}

void interval::flip_colors(Node* p) {
    p->red = !p->red;
    p->left->red = !p->left->red;
    p->right->red = !p->right->red;
}

//both children are black
interval::Node* interval::move_red_left(Node* p) {
    flip_colors(p);
//checks if right is red to turn into a left red
    if (is_red(p->right->left)) {
        p->right = rotate_right(p->right);
        p = rotate_left(p);

        flip_colors(p);
    }

    return p;
}

interval::Node* interval::move_red_right(Node* p) {
    flip_colors(p);

    if (is_red(p->left->left)) {
        p = rotate_right(p);

        flip_colors(p);
    }

    return p;
}

interval::Node* interval::balance(Node* p) {
    // Fix right-leaning red link
    if (is_red(p->right)) {
        p = rotate_left(p);
    }

    // Fix consecutive left red links
    if (is_red(p->left) && is_red(p->left->left)) {
        p = rotate_right(p);
    }

    // Fix two red children
    if (is_red(p->left) && is_red(p->right)) {
        flip_colors(p);
    }

    return p;
}

interval::Node* interval::remove_min(Node* p) {
    if (p->left == nullptr) {
        delete p;
        return nullptr;
    }

    // Prepare the left subtree for deletion
    if (!is_red(p->left) &&
        !is_red(p->left->left)) {

        p = move_red_left(p);
    }

    // Continue searching left
    p->left = remove_min(p->left);

    return balance(p);
}