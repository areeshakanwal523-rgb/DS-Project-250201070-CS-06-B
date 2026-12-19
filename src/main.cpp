#include <iostream>
#include <string>
#include <cstdlib>
#include "Baggage.h"
#include "Loader.h"
#include "DynArray.h"
#include "LinkedList.h"
#include "AVLTree.h"

// Small helper so one menu works for all three structures.
struct Store {
    int kind;  // 1 = Array, 2 = Linked List, 3 = AVL Tree
    DynArray arr;
    LinkedList list;
    AVLTree avl;

    void insert(const Baggage& b) {
        if (kind == 1) arr.insert(b);
        else if (kind == 2) list.insert(b);
        else avl.insert(b);
    }
    Baggage* search(const std::string& id) {
        if (kind == 1) return arr.search(id);
        if (kind == 2) return list.search(id);
        return avl.search(id);
    }
    bool updateStatus(const std::string& id, int s) {
        if (kind == 1) return arr.updateStatus(id, s);
        if (kind == 2) return list.updateStatus(id, s);
        return avl.updateStatus(id, s);
    }
    bool remove(const std::string& id) {
        if (kind == 1) return arr.remove(id);
        if (kind == 2) return list.remove(id);
        return avl.remove(id);
    }
    size_t size() const {
        if (kind == 1) return arr.size();
        if (kind == 2) return list.size();
        return avl.size();
    }
};

void printBaggage(const Baggage& b) {
    std::cout << b.id << " | " << b.passenger << " | " << b.flight << " | "
              << b.origin << "->" << b.dest << " | " << b.weight << "kg | "
              << statusName(b.status) << std::endl;
}

int main() {
    std::cout << "Airport Baggage Tracking System" << std::endl;
    std::cout << "Choose structure: 1) Array  2) Linked List  3) AVL Tree : ";
    int kind;
    std::cin >> kind;
    if (kind < 1 || kind > 3) kind = 3;

    Store* s = new Store;
    s->kind = kind;

    std::vector<Baggage> data = loadCSV("data/baggage_100k.csv");
    std::cout << "Loading " << data.size() << " records..." << std::endl;
    for (size_t i = 0; i < data.size(); i++) s->insert(data[i]);
    std::cout << "Loaded. Records in structure: " << s->size() << std::endl;

    int choice = 0;
    while (choice != 6) {
        std::cout << "\n1) Register  2) Search  3) Update Status  4) Delete  5) Display first 10  6) Exit\nChoice: ";
        std::cin >> choice;
        std::string id;
        if (choice == 1) {
            Baggage b;
            std::cout << "ID (e.g. BG900001): "; std::cin >> b.id;
            std::cout << "Passenger (one word): "; std::cin >> b.passenger;
            std::cout << "Flight: "; std::cin >> b.flight;
            std::cout << "Origin: "; std::cin >> b.origin;
            std::cout << "Destination: "; std::cin >> b.dest;
            std::cout << "Weight (kg): "; std::cin >> b.weight;
            b.status = 0;
            s->insert(b);
            std::cout << "Registered. Total: " << s->size() << std::endl;
        } else if (choice == 2) {
            std::cout << "ID: "; std::cin >> id;
            Baggage* p = s->search(id);
            if (p) printBaggage(*p); else std::cout << "Not found." << std::endl;
        } else if (choice == 3) {
            int st;
            std::cout << "ID: "; std::cin >> id;
            std::cout << "New status (0 CHECKED_IN, 1 LOADED, 2 IN_TRANSIT, 3 ARRIVED, 4 CLAIMED): ";
            std::cin >> st;
            if (st < 0 || st > 4) std::cout << "Invalid status." << std::endl;
            else std::cout << (s->updateStatus(id, st) ? "Updated." : "Not found.") << std::endl;
        } else if (choice == 4) {
            std::cout << "ID: "; std::cin >> id;
            std::cout << (s->remove(id) ? "Deleted." : "Not found.") << std::endl;
        } else if (choice == 5) {
            // Show the first 10 loaded records that still exist.
            int shown = 0;
            for (size_t i = 0; i < data.size() && shown < 10; i++) {
                Baggage* p = s->search(data[i].id);
                if (p) { printBaggage(*p); shown++; }
            }
        }
    }
    delete s;
    return 0;
}
