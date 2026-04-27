#include "hello.hpp"
#include <iostream>
#include <stdexcept>
#include "link.hpp"
#include <utility>

Link::Link(std::string material) : material(std::move(material)) {}

std::string Link::get_material() const {
    return material;
}

Node::Node(Link* link) : link(link), next(nullptr) {}

// ── LinkedList ───────────────────────────────────────────────────────────────

LinkedList::LinkedList() : head(nullptr), size(0) {}

LinkedList::~LinkedList() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}

void LinkedList::append(Link* link) {
    Node* new_node = new Node(link);

    if (head == nullptr) {
        head = new_node;
    } else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = new_node;
    }
    ++size;
}

void LinkedList::traverse() const {
    Node* current = head;
    int   index   = 0;
    while (current != nullptr) {
        std::cout << "[" << index << "] "
                  << current->link->get_material() << "\n";
        current = current->next;
        ++index;
    }
}

int LinkedList::get_size() const {
    return size;
}

bool LinkedList::is_empty() const {
    return head == nullptr;
}

std::string LinkedList::get_material_at(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index " + std::to_string(index) +
                                " is out of range (size=" +
                                std::to_string(size) + ")");
    }
    Node* current = head;
    for (int i = 0; i < index; ++i) {
        current = current->next;
    }
    return current->link->get_material();
}

Node* LinkedList::get_head() const {
    return head;
}