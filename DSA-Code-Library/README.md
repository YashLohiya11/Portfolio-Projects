# Comprehensive DSA Code Library (C++)

A centralized, header-only algorithmic library covering linear and
non-linear data structures, graph algorithms, and searching/sorting
routines — built with modern C++17 templates so every structure works
with any comparable type.

## What's inside

| Module | File | Highlights |
|---|---|---|
| AVL Tree | `include/AVLTree.hpp` | Self-balancing BST, O(log n) insert/remove/search, rotations |
| Hash Map | `include/HashMap.hpp` | Separate chaining, auto-resize at 0.75 load factor |
| Stack | `include/Stack.hpp` | Dynamic-array LIFO, O(1) push/pop |
| Queue | `include/Queue.hpp` | Linked-list FIFO, O(1) enqueue/dequeue |
| Graph | `include/Graph.hpp` | Dijkstra's shortest path, Prim's MST |
| Sorting | `include/Sorting.hpp` | QuickSort, MergeSort, HeapSort |
| Searching | `include/Searching.hpp` | Linear search, iterative & recursive binary search |

## Build & run

Requires a C++17 compiler (g++ 9+ or clang++ 10+) and `make`.

```bash
make run
```

This compiles `src/main.cpp`, which links every module together and
runs a full demo + correctness assertions for each data structure and
algorithm, printing results to the console.

To build without running:

```bash
make
./bin/dsa_library
```

To clean build artifacts:

```bash
make clean
```

## Usage example

```cpp
#include "include/AVLTree.hpp"
#include "include/Graph.hpp"

AVLTree<int> tree;
tree.insert(50);
tree.insert(30);
tree.insert(70);
bool found = tree.search(30); // true

Graph g(5);
g.addEdge(0, 1, 4);
g.addEdge(1, 2, 3);
auto distances = g.dijkstra(0); // shortest distance to every vertex
```

## Design notes

- Everything is header-only (templates), so you can drop any single
  header into another project with no linking step required.
- `AVLTree` and `HashMap` are generic (`template <typename T>` /
  `template <typename K, typename V>`), so they work with `int`,
  `std::string`, or your own comparable types.
- `Graph` supports both directed and undirected weighted graphs and
  exposes both raw distances (`dijkstra`) and full path reconstruction
  (`shortestPath`).
- The demo in `src/main.cpp` doubles as a lightweight test suite —
  each section ends with an `assert`-backed `[PASS]` check.
