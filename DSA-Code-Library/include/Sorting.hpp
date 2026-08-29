#ifndef SORTING_HPP
#define SORTING_HPP

#include <vector>
#include <algorithm>

// ============================================================
// Sorting - collection of classic sorting algorithms
//   quickSort  : O(n log n) average, in-place, Lomuto partition
//   mergeSort  : O(n log n) worst-case, stable, extra space
//   heapSort   : O(n log n) worst-case, in-place
// ============================================================
namespace Sorting {

template <typename T>
int partition(std::vector<T>& arr, int low, int high) {
    T pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

template <typename T>
void quickSortHelper(std::vector<T>& arr, int low, int high) {
    if (low < high) {
        int pivotIdx = partition(arr, low, high);
        quickSortHelper(arr, low, pivotIdx - 1);
        quickSortHelper(arr, pivotIdx + 1, high);
    }
}

template <typename T>
void quickSort(std::vector<T>& arr) {
    if (!arr.empty())
        quickSortHelper(arr, 0, static_cast<int>(arr.size()) - 1);
}

template <typename T>
void merge(std::vector<T>& arr, int left, int mid, int right) {
    std::vector<T> leftPart(arr.begin() + left, arr.begin() + mid + 1);
    std::vector<T> rightPart(arr.begin() + mid + 1, arr.begin() + right + 1);

    size_t i = 0, j = 0;
    int k = left;
    while (i < leftPart.size() && j < rightPart.size())
        arr[k++] = (leftPart[i] <= rightPart[j]) ? leftPart[i++] : rightPart[j++];
    while (i < leftPart.size()) arr[k++] = leftPart[i++];
    while (j < rightPart.size()) arr[k++] = rightPart[j++];
}

template <typename T>
void mergeSortHelper(std::vector<T>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, left, mid);
    mergeSortHelper(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

template <typename T>
void mergeSort(std::vector<T>& arr) {
    if (!arr.empty())
        mergeSortHelper(arr, 0, static_cast<int>(arr.size()) - 1);
}

template <typename T>
void heapify(std::vector<T>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

template <typename T>
void heapSort(std::vector<T>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

} // namespace Sorting

#endif // SORTING_HPP
