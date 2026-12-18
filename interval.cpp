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
// Compare keys (start, end, id) so identical time slots with different ids
// still have a strict order.
int interval::compare(long long s1, long long e1, int id1,
                      long long s2, long long e2, int id2) {
    if (s1 != s2)   return s1 < s2 ? -1 : 1;
    if (e1 != e2)   return e1 < e2 ? -1 : 1;
    if (id1 != id2) return id1 < id2 ? -1 : 1;
    return 0;
}

bool interval::overlaps(long long s1, long long e1, long long s2, long long e2) {
    // half-open [s, e): touching endpoints do not overlap
    return s1 < e2 && s2 < e1;
}

void interval::update_max(Node* p) {
    p->max_end = p->end;
    if (p->left)  p->max_end = std::max(p->max_end, p->left->max_end);
    if (p->right) p->max_end = std::max(p->max_end, p->right->max_end);
}
//////////////////////////////////////////////////
void interval::insert(long long start, long long end, int id) {
    if (start >= end) {
        throw std::invalid_argument("interval must have start < end");
    }
    m_root = insert(m_root, start, end, id);
    m_root->red = false;
}

interval::Node* interval::insert(Node* p, long long start, long long end, int id) { //insert a new interval
    if (p == nullptr) {
        return new Node(start, end, id);
    }
    // similar to BST insert, but the key is (start, end, id)
    int c = compare(start, end, id, p->start, p->end, p->id);

    if (c < 0) {
        p->left = insert(p->left, start, end, id);
    }
    else if (c > 0) {
        p->right = insert(p->right, start, end, id);
    }
    // c == 0: exact same event already stored, nothing to do

    update_max(p); // child subtree may have changed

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

bool interval::contains(long long start, long long end, int id) const {
    return contains(m_root, start, end, id);
}

bool interval::contains(Node* p, long long start, long long end, int id) const { //search for an interval
    while (p != nullptr) {
        int c = compare(start, end, id, p->start, p->end, p->id);
        if (c == 0) {
            return true;
        }
        p = (c < 0) ? p->left : p->right;
    }
    return false;
}
//////////////////////////////////////////////////
interval::Node* interval::find_min(Node* p) { //finds left most key
    while (p->left != nullptr) {
        p = p->left;
    }

    return p;
}
//////////////////////////////////////////////////
void interval::remove(long long start, long long end, int id) {
    // Make sure the interval exists
    if (!contains(start, end, id)) {
        return;
    }

    // Temporarily make the root red if both children are black
    if (!is_red(m_root->left) &&
        !is_red(m_root->right)) {

        m_root->red = true;
    }

    m_root = remove(m_root, start, end, id);

    // Make the root black again
    if (m_root != nullptr) {
        m_root->red = false;
    }
}

interval::Node* interval::remove(Node* p, long long start, long long end, int id) {

    // Search the left subtree
    if (compare(start, end, id, p->start, p->end, p->id) < 0) {

        if (!is_red(p->left) &&
            !is_red(p->left->left)) {

            p = move_red_left(p);
        }

        p->left = remove(p->left, start, end, id);
    }

    else {

        // Prepare for deletion on the right side
        if (is_red(p->left)) {
            p = rotate_right(p);
        }

        // no right child
        if (compare(start, end, id, p->start, p->end, p->id) == 0 &&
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
        if (compare(start, end, id, p->start, p->end, p->id) == 0) {

            // replace this node's contents with its successor's
            Node* temp = find_min(p->right);

            p->start = temp->start;
            p->end = temp->end;
            p->id = temp->id; // the id must travel with the interval

            p->right = remove_min(p->right);
        }

        // Continue searching right
        else {
            p->right = remove(p->right, start, end, id);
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
              << p->end << ")#" << p->id << " ";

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
// Rotations change which node is on top, so both nodes' max_end are
// recomputed: the lower node (p) first, since the new top (x) depends on it.
interval::Node* interval::rotate_left(Node* p) {
    Node* x = p->right;

    p->right = x->left;
    x->left = p;

    x->red = p->red;
    p->red = true;

    update_max(p);
    update_max(x);

    return x;
}

interval::Node* interval::rotate_right(Node* p) {
    Node* x = p->left;

    p->left = x->right;
    x->right = p;

    x->red = p->red;
    p->red = true;

    update_max(p);
    update_max(x);

    return x;
}

// colors only: no structural change, so max_end is unaffected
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
    // children (or this node's own interval) may have changed on the way
    // back up from a delete, so refresh max_end first
    update_max(p);

    // Fix right-leaning red link
    if (is_red(p->right) && !is_red(p->left)) {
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

//////////////////////////////////////////////////
// Conflict queries

// Finds ANY node overlapping [start, end), or nullptr. O(log n).
interval::Node* interval::collision(Node* p, long long start, long long end) const {
    while (p != nullptr) {
        if (overlaps(p->start, p->end, start, end)) {
            return p;
        }
        // Something in the left subtree ends after the query starts:
        // an overlap there is still possible, so go left. (Strict >
        // because intervals are half-open.) Otherwise the whole left
        // subtree is too early, so go right.
        if (p->left != nullptr && p->left->max_end > start) {
            p = p->left;
        } else {
            p = p->right;
        }
    }
    return nullptr;
}

bool interval::collision(long long start, long long end) const {
    return collision(m_root, start, end) != nullptr;
}

// Collects every overlapping id. O(k + log n).
void interval::collect(Node* p, long long start, long long end, std::vector<int>& out) const {
    if (p == nullptr) {
        return;
    }
    if (p->left != nullptr && p->left->max_end > start) {
        collect(p->left, start, end, out);
    }
    if (overlaps(p->start, p->end, start, end)) {
        out.push_back(p->id);
    }
    // everything in the right subtree starts at or after p->start, so if
    // p already starts at/after the query's end, nothing there can overlap
    if (p->start < end) {
        collect(p->right, start, end, out);
    }
}

std::vector<int> interval::find_all_conflicts(long long start, long long end) const {
    std::vector<int> out;
    collect(m_root, start, end, out);
    return out;
}

//////////////////////////////////////////////////
// Debug: invariant checking (check if BST and LLRB properties are maintained)

// lo/hi are the nodes bounding this subtree's keys (nullptr = unbounded)
int interval::check(Node* p, const Node* lo, const Node* hi) const {
    if (p == nullptr) {
        return 0;
    }

    // BST order on (start, end, id)
    if (lo && compare(p->start, p->end, p->id, lo->start, lo->end, lo->id) <= 0) return -1;
    if (hi && compare(p->start, p->end, p->id, hi->start, hi->end, hi->id) >= 0) return -1;

    // max_end must equal the true max of the subtree
    long long expected = p->end;
    if (p->left)  expected = std::max(expected, p->left->max_end);
    if (p->right) expected = std::max(expected, p->right->max_end);
    if (p->max_end != expected) return -1;

    // LLRB rules: no right-leaning red link, no two reds in a row
    if (is_red(p->right)) return -1;
    if (is_red(p) && is_red(p->left)) return -1;

    int lh = check(p->left, lo, p);
    int rh = check(p->right, p, hi);
    if (lh < 0 || rh < 0 || lh != rh) return -1; // black heights must match

    return lh + (is_red(p) ? 0 : 1);
}

bool interval::check_invariants() const {
    if (m_root == nullptr) {
        return true;
    }
    if (is_red(m_root)) {
        return false;
    }
    return check(m_root, nullptr, nullptr) >= 0;
}
