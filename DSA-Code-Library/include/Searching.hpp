#ifndef SEARCHING_HPP
#define SEARCHING_HPP

#include <vector>

// ============================================================
// Searching - classic search algorithms
//   linearSearch  : O(n), works on unsorted data
//   binarySearch  : O(log n), requires sorted data
// Both return the index of the found element, or -1.
// ============================================================
namespace Searching {

template <typename T>
int linearSearch(const std::vector<T>& arr, const T& target) {
    for (size_t i = 0; i < arr.size(); ++i)
        if (arr[i] == target) return static_cast<int>(i);
    return -1;
}

template <typename T>
int binarySearch(const std::vector<T>& sortedArr, const T& target) {
    int low = 0, high = static_cast<int>(sortedArr.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (sortedArr[mid] == target) return mid;
        if (sortedArr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Recursive variant of binary search
template <typename T>
int binarySearchRecursive(const std::vector<T>& sortedArr, const T& target, int low, int high) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (sortedArr[mid] == target) return mid;
    if (sortedArr[mid] < target)
        return binarySearchRecursive(sortedArr, target, mid + 1, high);
    return binarySearchRecursive(sortedArr, target, low, mid - 1);
}

} // namespace Searching

#endif // SEARCHING_HPP
