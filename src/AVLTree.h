#pragma once
#include "Baggage.h"
#include <string>

// AVL Tree: a balanced binary search tree keyed by Baggage id.
// Insert / Search / Update / Delete = O(log n) in every case.
class AVLTree {
    struct Node {
        Baggage data;
        Node* left;
        Node* right;
        int height;
    };
    Node* root;
    size_t count;

    static int h(Node* n) { return n ? n->height : 0; }
    static int maxi(int a, int b) { return a > b ? a : b; }
    static void fix(Node* n) { n->height = 1 + maxi(h(n->left), h(n->right)); }
    static int balance(Node* n) { return n ? h(n->left) - h(n->right) : 0; }

    // Right rotation (fixes Left-Left case).
    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        fix(y);
        fix(x);
        return x;
    }

    // Left rotation (fixes Right-Right case).
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        fix(x);
        fix(y);
        return y;
    }

    // Re-balance a node after insert or delete.
    static Node* rebalance(Node* n) {
        fix(n);
        int b = balance(n);
        if (b > 1) {                                   // left heavy
            if (balance(n->left) < 0)                  // Left-Right case
                n->left = rotateLeft(n->left);
            return rotateRight(n);                     // Left-Left case
        }
        if (b < -1) {                                  // right heavy
            if (balance(n->right) > 0)                 // Right-Left case
                n->right = rotateRight(n->right);
            return rotateLeft(n);                      // Right-Right case
        }
        return n;
    }

    Node* insertNode(Node* n, const Baggage& b) {
        if (!n) {
            Node* t = new Node;
            t->data = b;
            t->left = 0;
            t->right = 0;
            t->height = 1;
            count++;
            return t;
        }
        if (b.id < n->data.id) n->left = insertNode(n->left, b);
        else if (b.id > n->data.id) n->right = insertNode(n->right, b);
        else return n;                                 // duplicate id: ignore
        return rebalance(n);
    }

    static Node* minNode(Node* n) {
        while (n->left) n = n->left;
        return n;
    }

    // Delete a node by id; returns the new root of this subtree.
    Node* removeNode(Node* n, const std::string& id, bool& found) {
        if (!n) return 0;
        if (id < n->data.id) n->left = removeNode(n->left, id, found);
        else if (id > n->data.id) n->right = removeNode(n->right, id, found);
        else {
            found = true;
            if (!n->left || !n->right) {               // 0 or 1 child
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* s = minNode(n->right);               // 2 children: inorder successor
            n->data = s->data;
            bool dummy = false;
            n->right = removeNode(n->right, s->data.id, dummy);
        }
        return rebalance(n);
    }

    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    AVLTree() : root(0), count(0) {}
    ~AVLTree() { destroy(root); }

    size_t size() const { return count; }

    void insert(const Baggage& b) { root = insertNode(root, b); }

    // Search by id: go left or right at each node.
    Baggage* search(const std::string& id) {
        Node* p = root;
        while (p) {
            if (id == p->data.id) return &p->data;
            p = (id < p->data.id) ? p->left : p->right;
        }
        return 0;
    }

    bool updateStatus(const std::string& id, int newStatus) {
        Baggage* p = search(id);
        if (!p) return false;
        p->status = newStatus;
        return true;
    }

    // Delete baggage by id.
    bool remove(const std::string& id) {
        bool found = false;
        root = removeNode(root, id, found);
        if (found) count--;
        return found;
    }

    // Memory used in bytes (approximate): data + 2 pointers + height per node.
    size_t memoryBytes() const { return sizeof(*this) + count * sizeof(Node); }
};


