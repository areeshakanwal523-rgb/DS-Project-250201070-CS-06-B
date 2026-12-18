#pragma once
#include "Baggage.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

// Reads the CSV file and returns up to limit records (0 = read all).
inline std::vector<Baggage> loadCSV(const std::string& path, size_t limit = 0) {
    std::vector<Baggage> out;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string t[7];
        for (int i = 0; i < 7; i++) std::getline(ss, t[i], ',');
        Baggage b;
        b.id = t[0]; b.passenger = t[1]; b.flight = t[2];
        b.origin = t[3]; b.dest = t[4];
        b.weight = std::stoi(t[5]); b.status = std::stoi(t[6]);
        out.push_back(b);
        if (limit && out.size() == limit) break;
    }
    return out;
}
