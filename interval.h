//Due to the similarities between a interval, LLRB, and Interval tree, 
//this will be the basis of our self-balacning interval tree. 
#ifndef interval_H
#define interval_H

#include <iostream>
#include <algorithm> //for max

class interval {
private:

    struct Node {
        //interval, replaces "key"
        int start;
        int end;
        int max_end;

        Node* left;
        Node* right;
        bool red; //add color 

        Node(int s, int e) {
            start = s;
            end = e;
            max_end = e;

            left = nullptr;
            right = nullptr;
            red = true;
        }
    };

    Node* m_root;
    Node* insert(Node* p, int start, int end);
    Node* remove(Node* p, int start, int end);
    Node* find_min(Node* p);

    bool contains(Node* p, int start, int end) const;
    
    void inorder(Node* p) const;
    void clear(Node* p);
     int height(Node* p) const;

    //LLRB balancing  
    bool is_red(Node* p);

    Node* rotate_left(Node* p);
    Node* rotate_right(Node* p);

    void flip_colors(Node* p);
    
    //LLRB deletion balancing 
    Node* move_red_left(Node* p);
    Node* move_red_right(Node* p);
    Node* balance(Node* p);
    Node* remove_min(Node* p);

    void update_max(Node* p);

    bool overlaps(int s1, int e1, int s2, int e2);

    Node* collision(Node* p, int start, int end);

public:

    interval();
    ~interval();

    interval(const interval&) = delete;
    interval& operator=(const interval&) = delete; //prevents interval from being copied?
    //idk why this is important but when i had chat look over my work it said i needed to add this 
    void insert(int start, int end);
    void remove(int start, int end);
    void inorder() const;
    
    bool contains(int start, int end) const;
    bool empty() const;
    bool collision(int start, int end);

    int height() const;

    
};

#endif