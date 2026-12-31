/**
 * \file
 * \brief [Heap Sort Algorithm
 * (heap sort)](https://en.wikipedia.org/wiki/Heapsort) implementation
 *
 * \author [Ayaan Khan](http://github.com/ayaankhan98)
 * \author [Shlok Shah](https://github.com/ShlokShah2007)
 *
 * \details
 *  Heap-sort is a comparison-based sorting algorithm.
 *  Heap-sort can be thought of as an improved selection sort:
 *  like selection sort, heap sort divides its input into a sorted
 *  and an unsorted region, and it iteratively shrinks the unsorted
 *  region by extracting the largest element from it and inserting
 *  it into the sorted region. Unlike selection sort,
 *  heap sort does not waste time with a linear-time scan of the
 *  unsorted region; rather, heap sort maintains the unsorted region
 *  in a heap data structure to more quickly find the largest element
 *  in each step.
 *
 *  Time Complexity - \f$O(n \log(n))\f$
 *
 */
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

/**
 * \addtogroup sorting Sorting Algorithm
 * @{
 * \namespace heap_sort
 * \brief Functions for [Heap Sort
 * Algorithm](https://en.wikipedia.org/wiki/Heapsort) implementation
 */
namespace sorting {
namespace heap_sort {

/**
 * \brief The heapify procedure can be thought of as building a heap from
 * the bottom up by successively sifting downward to establish the
 * heap property.
 *
 * \tparam T Type of elements in the vector
 * \param arr Vector to be heapified
 * \param heap_size Size of the active heap prefix within `arr`
 * \param i Index of the element to sift down
 */
template <typename T>
void heapify(std::vector<T> &arr, std::size_t heap_size, std::size_t i) {
    if (heap_size > arr.size()) {
        return;
    }

    while (true) {
        std::size_t largest = i;
        std::size_t left = 2 * i + 1;
        std::size_t right = 2 * i + 2;

        if (left < heap_size && arr[left] > arr[largest]) {
            largest = left;
        }

        if (right < heap_size && arr[right] > arr[largest]) {
            largest = right;
        }

        if (largest == i) {
            break;
        }

        std::swap(arr[i], arr[largest]);
        i = largest;
    }
}

/**
 * \brief Sorts a vector using the heap sort algorithm.
 *
 * \tparam T Type of elements in the vector
 * \param arr Vector to be sorted
 */
template <typename T>
void heapSort(std::vector<T> &arr) {
    if (arr.size() <= 1) {
        return;
    }

    const std::size_t n = arr.size();

    // Build max heap from the last non-leaf node down to 0
    for (std::size_t i = n / 2; i > 0; --i) {
        heapify(arr, n, i - 1);
    }

    // Extract elements from heap one by one
    for (std::size_t i = n - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

}  // namespace heap_sort
}  // namespace sorting

/**
 * @}
 * \brief Test cases to test the heap sort algorithm
 */
static void test() {
    std::cout << "Test 1: Integer vector\n";
    std::vector<int> arr = {-10, 78, -1, -6, 7, 4, 94, 5, 99, 0};
    sorting::heap_sort::heapSort(arr);
    assert(std::is_sorted(arr.begin(), arr.end()));
    std::cout << "Test 1 Passed\n========================\n";

    std::cout << "Test 2: Double precision vector\n";
    std::vector<double> arr2 = {4.5, -3.6, 7.6, 0.0, 12.9};
    sorting::heap_sort::heapSort(arr2);
    assert(std::is_sorted(arr2.begin(), arr2.end()));
    std::cout << "Test 2 Passed\n========================\n";

    std::cout << "Test 3: Single element vector\n";
    std::vector<int> arr3 = {42};
    sorting::heap_sort::heapSort(arr3);
    assert(std::is_sorted(arr3.begin(), arr3.end()));
    std::cout << "Test 3 Passed\n========================\n";

    std::cout << "Test 4: Already sorted vector\n";
    std::vector<int> arr4 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    sorting::heap_sort::heapSort(arr4);
    assert(std::is_sorted(arr4.begin(), arr4.end()));
    std::cout << "Test 4 Passed\n========================\n";

    std::cout << "Test 5: Reverse sorted vector\n";
    std::vector<int> arr5 = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    sorting::heap_sort::heapSort(arr5);
    assert(std::is_sorted(arr5.begin(), arr5.end()));
    std::cout << "Test 5 Passed\n========================\n";

    std::cout << "Test 6: Empty vector\n";
    std::vector<int> arr6 = {};
    sorting::heap_sort::heapSort(arr6);
    assert(std::is_sorted(arr6.begin(), arr6.end()));
    std::cout << "Test 6 Passed\n========================\n";
}

/** Main function */
int main() {
    test();
    return 0;
}
