#pragma once
#include <string>

enum Status { CHECKED_IN = 0, LOADED, IN_TRANSIT, ARRIVED, CLAIMED };

inline const char* statusName(int s) {
    static const char* names[] = {"CHECKED_IN", "LOADED", "IN_TRANSIT", "ARRIVED", "CLAIMED"};
    return names[s];
}

struct Baggage {
    std::string id;         // key, e.g. BG000123
    std::string passenger;
    std::string flight;
    std::string origin;
    std::string dest;
    int weight;             // kg
    int status;             // Status enum
};
