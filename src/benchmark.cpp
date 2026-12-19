#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Baggage.h"
#include "Loader.h"
#include "DynArray.h"
#include "LinkedList.h"
#include "AVLTree.h"

static double nowMs() { return 1000.0 * (double)clock() / CLOCKS_PER_SEC; }

template <class DS>
void runOne(const char* name, size_t n, const std::vector<Baggage>& data,
            const std::vector<size_t>& pick, std::ofstream& out) {
    DS* ds = new DS;
    const size_t Q = pick.size();

    double t0 = nowMs();
    for (size_t i = 0; i < n; i++) ds->insert(data[i]);
    double tInsert = nowMs() - t0;

    double memMB = (double)ds->memoryBytes() / (1024.0 * 1024.0);

    t0 = nowMs();
    size_t hit = 0;
    for (size_t i = 0; i < Q; i++) if (ds->search(data[pick[i]].id)) hit++;
    double tSearch = nowMs() - t0;

    t0 = nowMs();
    for (size_t i = 0; i < Q; i++) ds->updateStatus(data[pick[i]].id, (int)(i % 5));
    double tUpdate = nowMs() - t0;

    t0 = nowMs();
    for (size_t i = 0; i < Q; i++) ds->remove(data[pick[i]].id);
    double tDelete = nowMs() - t0;

    std::cout << name << " n=" << n << " insert=" << tInsert << "ms search=" << tSearch
              << "ms update=" << tUpdate << "ms delete=" << tDelete
              << "ms mem=" << memMB << "MB (hits " << hit << "/" << Q << ")" << std::endl;
    out << name << "," << n << "," << tInsert << "," << tSearch << ","
        << tUpdate << "," << tDelete << "," << memMB << "\n";
    delete ds;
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
