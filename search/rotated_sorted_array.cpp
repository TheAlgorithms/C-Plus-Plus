/********************************************************************************
 * @file
 * @brief Search in Rotated Sorted Array
 * @details
 * A rotated sorted array is an array that was originally sorted in ascending
 * order but then rotated at some pivot point.
 *
 * For example:
 * Original array: [1, 2, 3, 4, 5, 6, 7]
 * Rotated array:  [4, 5, 6, 7, 1, 2, 3]
 *
 * Binary search can be modified to search in a rotated sorted array.
 * At every iteration, we calculate the middle element and determine
 * which half of the array is sorted.
 *
 * If the target lies within the sorted half, we search in that half.
 * Otherwise, we eliminate that half and search in the other half.
 *
 * ### Complexities
 *
 * Worst-case time complexity: O(log n)
 * Best-case time complexity: O(1)
 * Average time complexity: O(log n)
 * Space complexity: O(1)
 *
 * @author
 ********************************************************************************/

#include <algorithm>  /// for std::sort
#include <cassert>    /// for std::assert
#include <cstdint>
#include <iostream>   /// for IO operations
#include <vector>     /// for std::vector

/********************************************************************************
 * @namespace search
 * @brief Searching algorithms
 ********************************************************************************/
namespace search {

/********************************************************************************
 * @namespace rotated_binary_search
 * @brief Searching in a rotated sorted array
 ********************************************************************************/
namespace rotated_binary_search {

/********************************************************************************
 * @brief Main function which implements rotated binary search
 * @param arr vector to be searched
 * @param val value to be searched
 * @returns index of val in vector arr, or -1 if not found
 ********************************************************************************/
int binarySearch(const std::vector<int>& arr, int val) {

    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {

        int m = low + (high - low) / 2;

        // If middle element is the target
        if (arr[m] == val) {
            return m;
        }

        // Check if the left half is sorted
        if (arr[low] <= arr[m]) {

            // Check if target lies in the sorted left half
            if (val >= arr[low] && val < arr[m]) {
                high = m - 1;
            } else {
                low = m + 1;
            }

        }

        // Otherwise, the right half is sorted
        else {

            // Check if target lies in the sorted right half
            if (val > arr[m] && val <= arr[high]) {
                low = m + 1;
            } else {
                high = m - 1;
            }

        }
    }

    return -1;
}

}  // namespace rotated_binary_search

}  // namespace search


/********************************************************************************
 * @brief Self-test implementation #1
 * @returns void
 ********************************************************************************/
static void test1() {

    std::vector<int> arr = {4, 5, 6, 7, 0, 1, 2};

    int derived_ans =
        search::rotated_binary_search::binarySearch(arr, 0);

    std::cout << "Test #1: Index = " << derived_ans << std::endl;
}


void test2() {

    std::vector<int> arr = {4, 5, 6, 7, 0, 1, 2};

    int derived_ans =
        search::rotated_binary_search::binarySearch(arr, 3);

    std::cout << "Test #2: Index = " << derived_ans << std::endl;
}


void test3() {

    std::vector<int> arr = {6, 7, 8, 1, 2, 3, 4, 5};

    int derived_ans =
        search::rotated_binary_search::binarySearch(arr, 8);

    std::cout << "Test #3: Index = " << derived_ans << std::endl;
}


int main() {

    test1();
    test2();
    test3();

    return 0;
}