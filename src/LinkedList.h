#pragma once
#include "Baggage.h"
#include <string>

// Singly Linked List: each node points to the next one.
// Insert at head = O(1). Search/Update/Delete = O(n).
class LinkedList {
    struct Node {
        Baggage data;
        Node* next;
    };
    Node* head;
    size_t count;

public:
    LinkedList() : head(0), count(0) {}
    ~LinkedList() {
        while (head) {
            Node* t = head;
            head = head->next;
            delete t;
        }
    }

    size_t size() const { return count; }

    // Register baggage: new node becomes the head.
    void insert(const Baggage& b) {
        Node* n = new Node;
        n->data = b;
        n->next = head;
        head = n;
        count++;
    }

    // Search by id: walk through the nodes.
    Baggage* search(const std::string& id) {
        for (Node* p = head; p; p = p->next)
            if (p->data.id == id) return &p->data;
        return 0;
    }

    bool updateStatus(const std::string& id, int newStatus) {
        Baggage* p = search(id);
        if (!p) return false;
        p->status = newStatus;
        return true;
    }

    // Delete by id: keep a pointer to the previous node.
    bool remove(const std::string& id) {
        Node* prev = 0;
        Node* cur = head;
        while (cur) {
            if (cur->data.id == id) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // Memory used in bytes (approximate): every node has data + next pointer.
    size_t memoryBytes() const { return sizeof(*this) + count * sizeof(Node); }
};
