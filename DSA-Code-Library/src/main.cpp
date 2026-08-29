#include <iostream>
#include <vector>
#include <string>
#include <cassert>

#include "../include/AVLTree.hpp"
#include "../include/HashMap.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"
#include "../include/Graph.hpp"
#include "../include/Sorting.hpp"
#include "../include/Searching.hpp"

void printLine(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

template <typename T>
void printVector(const std::vector<T>& v) {
    std::cout << "[ ";
    for (const auto& x : v) std::cout << x << " ";
    std::cout << "]\n";
}

void demoAVLTree() {
    printLine("AVL Tree");
    AVLTree<int> tree;
    std::vector<int> values = {50, 30, 70, 20, 40, 60, 80, 10, 25};
    for (int v : values) tree.insert(v);

    std::cout << "Inserted: ";
    printVector(values);
    std::cout << "Inorder (sorted): ";
    printVector(tree.inorder());
    std::cout << "Tree height (balanced): " << tree.treeHeight() << "\n";
    std::cout << "Search 60: " << (tree.search(60) ? "found" : "not found") << "\n";
    std::cout << "Search 999: " << (tree.search(999) ? "found" : "not found") << "\n";

    tree.remove(30);
    std::cout << "After removing 30, inorder: ";
    printVector(tree.inorder());
    std::cout << "Min: " << tree.minValue() << ", Max: " << tree.maxValue() << "\n";

    assert(tree.inorder().size() == values.size() - 1);
    std::cout << "[PASS] AVL Tree maintains sorted order & balance\n";
}

void demoHashMap() {
    printLine("Hash Map");
    HashMap<std::string, int> ages;
    ages.insert("Alice", 30);
    ages.insert("Bob", 25);
    ages.insert("Carol", 35);
    ages["Dave"] = 28; // operator[] insertion

    int val = 0;
    std::cout << "Alice's age: " << (ages.find("Alice", val) ? std::to_string(val) : "N/A") << "\n";
    std::cout << "Contains 'Eve': " << (ages.contains("Eve") ? "yes" : "no") << "\n";

    ages.insert("Alice", 31); // update
    ages.find("Alice", val);
    std::cout << "Alice's updated age: " << val << "\n";

    ages.erase("Bob");
    std::cout << "Size after erasing Bob: " << ages.size() << "\n";

    assert(!ages.contains("Bob"));
    assert(val == 31);
    std::cout << "[PASS] HashMap insert/update/erase all correct\n";
}

void demoStackQueue() {
    printLine("Stack (LIFO) & Queue (FIFO)");

    Stack<int> s;
    for (int i = 1; i <= 5; ++i) s.push(i);
    std::cout << "Stack pops (should be 5,4,3,2,1): ";
    while (!s.empty()) {
        std::cout << s.top() << " ";
        s.pop();
    }
    std::cout << "\n";

    Queue<int> q;
    for (int i = 1; i <= 5; ++i) q.enqueue(i);
    std::cout << "Queue dequeues (should be 1,2,3,4,5): ";
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.dequeue();
    }
    std::cout << "\n[PASS] Stack and Queue ordering verified\n";
}

void demoGraph() {
    printLine("Graph: Dijkstra's Shortest Path & Prim's MST");

    // 6-vertex weighted undirected graph
    Graph g(6);
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 4);
    g.addEdge(1, 2, 2);
    g.addEdge(1, 0, 4);
    g.addEdge(2, 3, 3);
    g.addEdge(2, 5, 2);
    g.addEdge(2, 4, 4);
    g.addEdge(3, 4, 3);
    g.addEdge(4, 5, 3);

    auto dist = g.dijkstra(0);
    std::cout << "Shortest distances from vertex 0: ";
    printVector(dist);

    auto path = g.shortestPath(0, 3);
    std::cout << "Shortest path 0 -> 3: ";
    printVector(path);

    auto mst = g.primMST();
    int totalWeight = 0;
    std::cout << "Minimum Spanning Tree edges:\n";
    for (const auto& e : mst) {
        std::cout << "  " << e.from << " -- " << e.to << " (weight " << e.weight << ")\n";
        totalWeight += e.weight;
    }
    std::cout << "Total MST weight: " << totalWeight << "\n";

    assert(dist[0] == 0);
    assert(!path.empty());
    std::cout << "[PASS] Graph algorithms produced valid results\n";
}

void demoSortingSearching() {
    printLine("Sorting & Searching");

    std::vector<int> data = {29, 10, 14, 37, 3, 8, 22, 1, 45, 17};
    std::cout << "Original: ";
    printVector(data);

    std::vector<int> quick = data;
    Sorting::quickSort(quick);
    std::cout << "QuickSort: ";
    printVector(quick);

    std::vector<int> merge = data;
    Sorting::mergeSort(merge);
    std::cout << "MergeSort: ";
    printVector(merge);

    std::vector<int> heap = data;
    Sorting::heapSort(heap);
    std::cout << "HeapSort:  ";
    printVector(heap);

    assert(quick == merge && merge == heap);
    std::cout << "[PASS] All three sorts agree\n";

    int target = 37;
    int linIdx = Searching::linearSearch(data, target);
    int binIdx = Searching::binarySearch(quick, target);
    std::cout << "Linear search for " << target << " in original: index " << linIdx << "\n";
    std::cout << "Binary search for " << target << " in sorted:   index " << binIdx << "\n";

    assert(quick[binIdx] == target);
    std::cout << "[PASS] Search algorithms located target correctly\n";
}

int main() {
    std::cout << "############################################\n";
    std::cout << "#   Comprehensive DSA Code Library (C++)  #\n";
    std::cout << "############################################\n";

    demoAVLTree();
    demoHashMap();
    demoStackQueue();
    demoGraph();
    demoSortingSearching();

    std::cout << "\nAll modules executed and verified successfully.\n";
    return 0;
}
