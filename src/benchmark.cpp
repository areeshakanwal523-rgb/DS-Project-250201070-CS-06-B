#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include "Baggage.h"
#include "Loader.h"
#include "DynArray.h"
#include "LinkedList.h"
#include "AVLTree.h"
#include <windows.h>

// High-resolution timer (microsecond precision on Windows).
static double nowMs() {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return 1000.0 * (double)c.QuadPart / (double)f.QuadPart;
}

// Runs the full workload R times on a fresh structure and averages the times.
template <class DS>
void runOne(const char* name, size_t n, const std::vector<Baggage>& data,
            const std::vector<size_t>& pick, std::ofstream& out) {
    const int R = 3;
    const size_t Q = pick.size();
    double sI = 0, sS = 0, sU = 0, sD = 0, mem = 0;
    size_t hit = 0;

    for (int r = 0; r < R; r++) {
        DS* ds = new DS;

        double t0 = nowMs();
        for (size_t i = 0; i < n; i++) ds->insert(data[i]);
        sI += nowMs() - t0;

        mem = (double)ds->memoryBytes() / (1024.0 * 1024.0);

        t0 = nowMs();
        hit = 0;
        for (size_t i = 0; i < Q; i++) if (ds->search(data[pick[i]].id)) hit++;
        sS += nowMs() - t0;

        t0 = nowMs();
        for (size_t i = 0; i < Q; i++) ds->updateStatus(data[pick[i]].id, (int)(i % 5));
        sU += nowMs() - t0;

        t0 = nowMs();
        for (size_t i = 0; i < Q; i++) ds->remove(data[pick[i]].id);
        sD += nowMs() - t0;

        delete ds;
    }

    double tI = sI / R, tS = sS / R, tU = sU / R, tD = sD / R;
    std::cout << std::fixed << std::setprecision(3);
    std::cout << name << " n=" << n << " insert=" << tI << "ms search=" << tS
              << "ms update=" << tU << "ms delete=" << tD
              << "ms mem=" << mem << "MB (hits " << hit << "/" << Q << ")" << std::endl;
    out << std::fixed << std::setprecision(4);
    out << name << "," << n << "," << tI << "," << tS << ","
        << tU << "," << tD << "," << mem << "\n";
}

int main() {
    std::vector<Baggage> all = loadCSV("data/baggage_100k.csv");
    if (all.size() < 100000) { std::cout << "Dataset missing!" << std::endl; return 1; }

    std::ofstream out("benchmarks/results.csv");
    out << "structure,n,insert_ms,search_ms,update_ms,delete_ms,memory_mb\n";

    size_t sizes[4] = {10000, 25000, 50000, 100000};
    srand(42);
    for (int s = 0; s < 4; s++) {
        size_t n = sizes[s];
        // 1000 distinct random existing records to search, update and delete.
        std::vector<size_t> pick;
        std::vector<bool> used(n, false);
        while (pick.size() < 1000) {
            size_t r = ((size_t)rand() * 32768 + (size_t)rand()) % n;
            if (!used[r]) { used[r] = true; pick.push_back(r); }
        }
        runOne<DynArray>("Array", n, all, pick, out);
        runOne<LinkedList>("LinkedList", n, all, pick, out);
        runOne<AVLTree>("AVL", n, all, pick, out);
    }
    out.close();
    std::cout << "Saved benchmarks/results.csv" << std::endl;
    return 0;
}
