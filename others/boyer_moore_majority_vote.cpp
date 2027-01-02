/**
 * @file
 * @brief Implementation of the [Boyer–Moore Majority Vote
 * algorithm](https://en.wikipedia.org/wiki/Boyer%E2%80%93Moore_majority_vote_algorithm)
 * (Majority Element problem).
 * @details
 * Problem link: https://leetcode.com/problems/majority-element/description/
 *
 * ### Intuition
 * 1) A majority element appears strictly more than \f$ \left\lfloor \frac{n}{2} \right\rfloor \f$ times in the
 *    array.
 * 2) If we pair up each occurrence of the majority element with a different
 *    element and cancel both out, the majority element will always remain at
 *    the end because it outnumbers all other elements combined.
 * 3) Instead of using \f$O(n)\f$ extra space with a hash map to count frequencies,
 *    we can track a single running candidate and a vote counter in \f$O(1)\f$ space.
 *
 * ### Approach
 * 1) Initialize `candidate` and `count = 0`.
 * 2) Traverse through the input array `nums`:
 *    - If `count == 0`, set `candidate` to the current element and `count = 1`.
 *    - Else if the current element equals `candidate`, increment `count`.
 *    - Else, decrement `count` (canceling out a pair of distinct elements).
 * 3) Perform a second verification pass to count the actual occurrences of
 *    `candidate` and confirm it appears more than
 *    \f$ \left\lfloor \frac{n}{2} \right\rfloor \f$ times (returning
 *    `std::nullopt` if no majority element exists).
 *
 * Time Complexity: \f$O(n)\f$
 *
 * Space Complexity: \f$O(1)\f$
 **/

#include <cassert>   // for assert
#include <iostream>  // for IO operations
#include <optional>  // for std::optional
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
     * @return The majority element if it exists, otherwise std::nullopt.
     */
    std::optional<int> majorityElement(const std::vector<int>& nums) {
        if (nums.empty()) {
            return std::nullopt;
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

        return std::nullopt;  // No majority element exists.
    }
};

/// @cond test
/**
 * @brief Self-test implementations
 * @returns void
 */
static void tests() {
    Boyer_Moore_Majority_Vote soln;
    assert(soln.majorityElement({3, 2, 3}) == 3);
    assert(soln.majorityElement({2, 2, 1, 1, 1, 2, 2}) == 2);
    assert(soln.majorityElement({1}) == 1);           // Single element
    assert(soln.majorityElement({-1, -1, 2}) == -1);  // -1 is the majority
    assert(soln.majorityElement({1, 2, 3, 4}) ==
           std::nullopt);  // No majority element exists
    assert(soln.majorityElement({}) == std::nullopt);  // Empty vector
    std::cout << "All test cases passed!\n";
}

/**
 * @brief Main function.
 * @return 0 on successful execution.
 */
int main() {
    tests();  // run self-test implementations
    return 0;
}
/// @endcond
