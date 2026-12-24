# DSA Code Library (C++)

A header-only C++17 library of common data structures and algorithms. The containers are templates: the tree
works with any type that can be compared, and the hash map with any key C++ can hash. The graph uses whole-number
vertices and weights. Any single header can be dropped into another project without a linking step.

## Contents

| Module | File | Details |
|---|---|---|
| AVL tree | `include/AVLTree.hpp` | Self-balancing BST with rotations; O(log n) insert, remove and search |
| Hash map | `include/HashMap.hpp` | Separate chaining, resizes at a 0.75 load factor |
| Stack | `include/Stack.hpp` | Dynamic-array LIFO, O(1) push and pop |
| Queue | `include/Queue.hpp` | Linked-list FIFO, O(1) enqueue and dequeue |
| Graph | `include/Graph.hpp` | Weighted, directed or undirected; Dijkstra with path reconstruction, Prim's MST |
| Sorting | `include/Sorting.hpp` | Quicksort, merge sort, heapsort |
| Searching | `include/Searching.hpp` | Linear search, iterative and recursive binary search |

## Build and run

Needs g++ 9+ (or clang++ 10+) and `make`.

```bash
make run      # build with -std=c++17 -Wall -Wextra -O2 and run the demo
make          # build only, binary at bin/dsa_library
make clean
```

`src/main.cpp` exercises every module and ends each section with an `assert`-backed `[PASS]` line, so it also works
as a small test suite.

## Example

```cpp
#include "include/AVLTree.hpp"
#include "include/Graph.hpp"

AVLTree<int> tree;
tree.insert(50);
tree.insert(30);
tree.insert(70);
bool found = tree.search(30);          // true

Graph g(5);
g.addEdge(0, 1, 4);
g.addEdge(1, 2, 3);
auto dist = g.dijkstra(0);             // shortest distance to every vertex
auto path = g.shortestPath(0, 2);      // vertices on the shortest path
```
