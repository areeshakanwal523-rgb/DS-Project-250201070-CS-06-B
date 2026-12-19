# Airport Baggage Tracking & Retrieval System

**Course:** 209111 - Data Structures (Fall 2026), Institute of Space Technology
**Student:** Areesha Kanwal | **Reg No:** 250201070 | **Section:** CS6B

## Problem Statement

Manage 100,000 airport baggage records and compare insertion, searching, deletion and status updates across three data structures built from scratch in C++:

1. Unsorted Dynamic Array
2. Singly Linked List
3. AVL Tree

Records are keyed by Baggage ID (e.g. BG003814). Benchmarks run at N = 10,000, 25,000, 50,000 and 100,000.

## Repository Structure

- src/ : C++ source (Baggage.h, Loader.h, DynArray.h, LinkedList.h, AVLTree.h, main.cpp, benchmark.cpp)
- data_scripts/ : dataset generator and plot script (Python)
- benchmarks/ : benchmark output (results.csv, generated locally)
- report/ : plots and report

## Build and Run (Windows, MinGW g++)

    python data_scripts\generate_data.py 100000
    g++ -std=c++11 -O2 src\main.cpp -o baggage.exe
    .\baggage.exe
    g++ -std=c++11 -O2 src\benchmark.cpp -o benchmark.exe
    .\benchmark.exe
    python data_scripts\plot_results.py

main.cpp is the interactive CLI (Register, Search, Update Status, Delete, Display). benchmark.cpp runs 1000 search, 1000 update and 1000 delete operations per structure and size (3 runs averaged) and writes benchmarks/results.csv. It uses windows.h for a high-resolution timer, so it builds on Windows only.

## Benchmark Results (N = 100,000, measured on my laptop)

| Structure | Insert (ms) | Search x1000 (ms) | Update x1000 (ms) | Delete x1000 (ms) | Est. memory (MB) |
|---|---|---|---|---|---|
| Unsorted Array | 101.4 | 1009.6 | 1012.1 | 1016.6 | 16.00 |
| Linked List | 49.7 | 1633.9 | 1627.7 | 1630.7 | 12.59 |
| AVL Tree | 144.7 | 0.93 | 0.87 | 1.35 | 13.35 |

Memory is estimated from sizeof of the structure and its nodes (it excludes heap storage inside std::string), using the same method for all three. Plots: report/benchmark_plots.png.

## Summary

AVL Tree is best for search, update and delete (O(log n)). Linked List is worst for those operations (O(n)). Insertion is cheapest for the Linked List and costliest for the AVL Tree because of balancing and rotations.
