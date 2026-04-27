#ifndef HELLO_HPP
#define HELLO_HPP

#include "link.hpp"
#include <string>

class Node {
public:
    Link* link;
    Node* next;

    explicit Node(Link* link);
};

class LinkedList {
private:
    Node* head;
    int   size;

public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList&)            = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void append(Link* link);
    void traverse() const;

    int         get_size()                 const;
    bool        is_empty()                 const;
    std::string get_material_at(int index) const;
    Node*       get_head()                 const;
};

#endif // HELLO_HPP}