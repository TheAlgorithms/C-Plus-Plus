/******************************************************************************
 * @file
 * @brief [Binary search
 * algorithm](https://en.wikipedia.org/wiki/Binary_search_algorithm)
 * @details
 * Binary search is a search algorithm that finds the position of a target value
 * within a sorted array.Just like looking for a word in a dictionary, in binary search we compare the target value to the middle
 * element of the array. If they are not equal, then the half in which the target
 * cannot lie is eliminated and the search continues on the remaining half,
 * again taking the middle element to compare to the target value, and repeating
 * this until the target value is found. If the search ends with the remaining
 * half being empty, the target is not in the array.
 *
 * ### Implementation
 *
 * Binary search works on sorted arrays. It begins by comparing an
 * element in the middle of the array with the target value. If the target value
 * matches the element, its position in the array is returned. If the target
 * value is less than the element, the search continues in the lower half of
 * the array. If the target value is greater than the element, the search
 * continues in the upper half of the array. By doing this, the algorithm
 * eliminates the half in which the target value cannot lie in each iteration.
 *
 * ### Complexities
 *
 * //n is the number of element in the array.
 *
 * Worst-case time complexity	O(log n)
 * Best-case time complexity	O(1)
 * Average time complexity	    O(log n)
 * space complexity  0(1)
 * Worst-case space complexity  0(1)
 *
 * @author [Lajat Manekar](https://github.com/Lazeeez)
 * @author Unknown author
 *******************************************************************************/

#include <algorithm>  /// for std::sort function
#include <cassert>    /// for std::assert
#include <cstdint>
#include <iostream>   /// for IO operations
#include <vector>     /// for std::vector
/******************************************************************************
 * @namespace search
 * @brief Searching algorithms
 *******************************************************************************/
namespace search {

/******************************************************************************
 * @namespace binary_search
 * @brief Binary search searching algorihm
 *******************************************************************************/
namespace binary_search {

/******************************************************************************
 * @brief The main function which implements binary search
 * @param arr vector to be searched in
 * @param val value to be searched
 * @returns @param int index of val in vector arr, or -1 if not found
 *******************************************************************************/
int64_t binarySearch(const std::vector<uint64_t>& arr, uint64_t val) {
    if (arr.empty()) {
        return -1;  // empty array: value not found
    }
    uint64_t low = 0;                // set the lowest point of the vector.
    uint64_t high = arr.size() - 1;  // set the highest point of the vector.

    while (low <= high) {
        uint64_t m = low + (high - low) / 2;  // set the pivot point

        if (val == arr[m]) {
            return static_cast<int64_t>(m);
        } /****************************************************
           * if pivot point is the val, return it,
           * else check if val is greater or smaller than pivot value
           * and set the next pivot point accordingly.
           ****************************************************/
        else if (val < arr[m]) {
            if (m == 0) {
                return -1;  // cannot go lower
            }
            high = m - 1;
        } else {
            low = m + 1;
        }
    }
    return -1;  // if val is not in the array, return -1.
}

}  // namespace binary_search

}  // namespace search

/*******************************************************************************
 * @brief Self-test implementation #1
 * @returns void
 *******************************************************************************/
static void test1() {
    // testcase #1
    // array = [1,3,5,7,9,8,6,4,2] , Value = 4
    std::vector<uint64_t> arr = {1, 3, 5, 7, 9, 8, 6, 4, 2};
    std::sort(arr.begin(), arr.end());
    uint64_t val = 4;
    int64_t index = binary_search::binarySearch(arr, val);
    assert(index == 3);  // sorted: [1,2,3,4,5,6,7,8,9], 4 is at index 3

    // testcase #2
    // array = [1,3,5,7,9,8,6,4,2] , Value = 10
    val = 10;
    index = binary_search::binarySearch(arr, val);
    assert(index == -1);  // 10 not in array

    // testcase #3: empty array
    std::vector<uint64_t> empty_arr;
    index = binary_search::binarySearch(empty_arr, 1);
    assert(index == -1);  // empty array: not found

    std::cout << "Test 1 passed\n";
}

/*******************************************************************************
 * @brief Self-test implementation #2
 * @returns void
 *******************************************************************************/
static void test2() {
    // testcase #1
    // array = [1,2,3,4,5,6,7,8,9] , Value = 1
    std::vector<uint64_t> arr = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    uint64_t val = 1;
    int64_t index = binary_search::binarySearch(arr, val);
    assert(index == 0);  // first element

    // testcase #2
    // array = [1,2,3,4,5,6,7,8,9] , Value = 9
    val = 9;
    index = binary_search::binarySearch(arr, val);
    assert(index == 8);  // last element

    // testcase #3
    // array = [1,2,3,4,5,6,7,8,9] , Value = 5
    val = 5;
    index = binary_search::binarySearch(arr, val);
    assert(index == 4);  // middle element

    std::cout << "Test 2 passed\n";
}

/*******************************************************************************
 * @brief Self-test implementation #3
 * @returns void
 *******************************************************************************/
static void test3() {
    // testcase #1
    // array = [10,20,30,40,50] , Value = 30
    std::vector<uint64_t> arr = {10, 20, 30, 40, 50};
    uint64_t val = 30;
    int64_t index = binary_search::binarySearch(arr, val);
    assert(index == 2);

    // testcase #2
    // array = [10,20,30,40,50] , Value = 100
    val = 100;
    index = binary_search::binarySearch(arr, val);
    assert(index == -1);

    std::cout << "Test 3 passed\n";
}

int main() {
    test1();  // run self-test implementation #1
    test2();  // run self-test implementation #2
    test3();  // run self-test implementation #3

    return 0;
}
