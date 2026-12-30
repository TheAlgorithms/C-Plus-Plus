/**
 * \file
 * \brief C++ program to implement [Jump
 * Search](https://en.wikipedia.org/wiki/Jump_search)
 */
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

/** jump search implementation
 */
int jumpSearch(const std::vector<int>& arr, int x) {
    int n = static_cast<int>(arr.size());

    // Returns early if array is empty
    if (n <= 0) return -1;

    // Finding block size to be jumped
    int step = static_cast<int>(std::sqrt(n));

    // Finding the block where element is
    // present (if it is present)
    int prev = 0;
    while (arr[std::min(step, n) - 1] < x) {
        prev = step;
        step += static_cast<int>(std::sqrt(n));
        if (prev >= n)
            return -1;
    }

    // Doing a linear search for x in block
    // beginning with prev.
    while (arr[prev] < x) {
        prev++;

        // If we reached next block or end of
        // array, element is not present.
        if (prev == std::min(step, n))
            return -1;
    }
    // If element is found
    if (arr[prev] == x)
        return prev;

    return -1;
}

// Driver program to test function
int main() {
    const std::vector<int> arr = {0,  1,  1,  2,  3,   5,   8,   13,
                                  21, 34, 55, 89, 144, 233, 377, 610};
    const int x = 55;

    // Find the index of 'x' using Jump Search
    const int index = jumpSearch(arr, x);

    // Print the index where 'x' is located
    std::cout << "\nNumber " << x << " is at index " << index;
    assert(index == 10);

    // Empty array should return -1
    assert(jumpSearch({}, x) == -1);
    return 0;
}
