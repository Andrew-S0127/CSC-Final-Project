// Self-balancing interval tree: a left-leaning red-black (LLRB) tree whose
// nodes are intervals [start, end) with an id, augmented with max_end (the
// largest end time in each node's subtree) so overlap queries run in
// O(log n) for one conflict and O(k + log n) for all k conflicts.
//
// Ordering key: (start, end, id). Including id means two different events
// with the identical time slot are both stored (that is exactly the
// double-booking case a scheduler must detect).
#ifndef interval_H
#define interval_H

#include <iostream>
#include <algorithm> // for max
#include <stdexcept>
#include <vector>

class interval {
private:

    struct Node {
        // interval + id replace the single "key"
        long long start;
        long long end;
        long long max_end; // max end of this node's whole subtree
        int id;

        Node* left;
        Node* right;
        bool red; // LLRB color

        Node(long long s, long long e, int i) {
            start = s;
            end = e;
            max_end = e;
            id = i;

            left = nullptr;
            right = nullptr;
            red = true;
        }
    };

    Node* m_root;

    // three-way compare of (start, end, id) keys: <0, 0, >0
    static int compare(long long s1, long long e1, int id1,
                       long long s2, long long e2, int id2);

    Node* insert(Node* p, long long start, long long end, int id);
    Node* remove(Node* p, long long start, long long end, int id);
    Node* find_min(Node* p);

    bool contains(Node* p, long long start, long long end, int id) const;

    void inorder(Node* p) const;
    void clear(Node* p);
    int height(Node* p) const;

    // LLRB balancing
    static bool is_red(Node* p);

    Node* rotate_left(Node* p);
    Node* rotate_right(Node* p);

    void flip_colors(Node* p);

    // LLRB deletion balancing
    Node* move_red_left(Node* p);
    Node* move_red_right(Node* p);
    Node* balance(Node* p);
    Node* remove_min(Node* p);

    // recompute p->max_end from p and its children
    void update_max(Node* p);

    // half-open overlap test
    static bool overlaps(long long s1, long long e1, long long s2, long long e2);

    Node* collision(Node* p, long long start, long long end) const;
    void collect(Node* p, long long start, long long end, std::vector<int>& out) const;

    // returns black height of subtree, or -1 if any invariant is broken
    int check(Node* p, const Node* lo, const Node* hi) const;

public:

    interval();
    ~interval();

    // copying would double-delete the nodes, so it is disabled
    interval(const interval&) = delete;
    interval& operator=(const interval&) = delete;

    void insert(long long start, long long end, int id);
    void remove(long long start, long long end, int id);
    void inorder() const;

    bool contains(long long start, long long end, int id) const;
    bool empty() const;

    // true if [start, end) overlaps any stored interval
    bool collision(long long start, long long end) const;

    // ids of every stored interval overlapping [start, end)
    std::vector<int> find_all_conflicts(long long start, long long end) const;

    int height() const;

    // debug: verifies BST order, max_end, and all LLRB rules
    bool check_invariants() const;
};

#endif
