/**
 * @file
 * @brief Implementation of the [Boyer–Moore Majority Vote
 * (Majority Element problem).
 * @details
 * Problem link: https://leetcode.com/problems/majority-element/description/
 *
 * Intuition:
 * 1) A majority element appears strictly more than floor(n / 2) times in the
 *    array.
 * 2) If we pair up each occurrence of the majority element with a different
 *    element and cancel both out, the majority element will always remain at
 *    the end because it outnumbers all other elements combined.
 * 3) Instead of using O(n) extra space with a hash map to count frequencies,
 *    we can track a single running candidate and a vote counter in O(1) space.
 *
 * Approach:
 * 1) Initialize `candidate` and `count = 0`.
 * 2) Traverse through the input array `nums`:
 *    - If `count == 0`, set `candidate` to the current element and `count = 1`.
 *    - Else if the current element equals `candidate`, increment `count`.
 *    - Else, decrement `count` (canceling out a pair of distinct elements).
 * 3) Perform a second verification pass to count the actual occurrences of
 *    `candidate` and confirm it appears more than n / 2 times (returning `-1`
 *    if no majority element exists).
 *
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 **/

#include <cassert>   // for assert
#include <iostream>  // for IO operations
#include <vector>    // for std::vector

/**
 * @class Boyer_Moore_Majority_Vote
 * @brief Class that implements the Boyer–Moore Majority Vote Algorithm.
 */
class Boyer_Moore_Majority_Vote {
 public:
    /**
     * @brief Function to find the majority element in an array.
     * @param nums Input vector of integers.
     * @return The majority element if it exists, otherwise -1.
     */
    int majorityElement(const std::vector<int>& nums) {
        if (nums.empty()) {
            return -1;
        }
        int candidate = nums[0];
        int count = 0;

        // Phase 1: Candidate selection using pairwise cancellation.
        for (int num : nums) {
            if (count == 0) {
                candidate = num;
                count = 1;
            } else if (num == candidate) {
                count++;
            } else {
                count--;
            }
        }

        // Phase 2: Verify that the candidate appears > n / 2 times.
        int occurrences = 0;
        for (int num : nums) {
            if (num == candidate) {
                occurrences++;
            }
        }

        if (occurrences > static_cast<int>(nums.size()) / 2) {
            return candidate;
        }

        return -1;  // Return -1 if no majority element exists.
    }
};

/**
 * @brief Self-test implementations
 * @returns void
 */
static void tests() {
    Boyer_Moore_Majority_Vote soln;
    assert(soln.majorityElement({3, 2, 3}) == 3);
    assert(soln.majorityElement({2, 2, 1, 1, 1, 2, 2}) == 2);
    assert(soln.majorityElement({1}) == 1);  // Single element
    assert(soln.majorityElement({1, 2, 3, 4}) ==
           -1);                           // No majority element exists
    assert(soln.majorityElement({}) == -1);  // Test case for empty vector
    std::cout << "All test cases passed!" << std::endl;
}

/**
 * @brief Main function.
 * @return 0 on successful execution.
 */
int main() {
    tests();  // run self-test implementations
    return 0;
}