#pragma once
#include "Baggage.h"
#include <string>

// Unsorted Dynamic Array: records are stored one after another.
// Insert at end = O(1) amortized. Search/Update/Delete = O(n).
class DynArray {
    Baggage* data;
    size_t count;
    size_t cap;

    void grow() {
        size_t newCap = (cap == 0) ? 16 : cap * 2;
        Baggage* nd = new Baggage[newCap];
        for (size_t i = 0; i < count; i++) nd[i] = data[i];
        delete[] data;
        data = nd;
        cap = newCap;
    }

public:
    DynArray() : data(0), count(0), cap(0) {}
    ~DynArray() { delete[] data; }

    size_t size() const { return count; }

    // Register baggage: add at the end.
    void insert(const Baggage& b) {
        if (count == cap) grow();
        data[count++] = b;
    }

    // Search by id: linear scan. Returns pointer or 0 if not found.
    Baggage* search(const std::string& id) {
        for (size_t i = 0; i < count; i++)
            if (data[i].id == id) return &data[i];
        return 0;
    }

    // Update status: find, then change.
    bool updateStatus(const std::string& id, int newStatus) {
        Baggage* p = search(id);
        if (!p) return false;
        p->status = newStatus;
        return true;
    }

    // Delete by id: find, then copy the last element into that slot.
    bool remove(const std::string& id) {
        for (size_t i = 0; i < count; i++) {
            if (data[i].id == id) {
                data[i] = data[count - 1];
                count--;
                return true;
            }
        }
        return false;
    }

    // Memory used in bytes (approximate).
    size_t memoryBytes() const { return sizeof(*this) + cap * sizeof(Baggage); }

    const Baggage& at(size_t i) const { return data[i]; }
};
