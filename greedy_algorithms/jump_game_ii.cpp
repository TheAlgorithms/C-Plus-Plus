/**
 * @file
 * @brief [Jump Game II](https://leetcode.com/problems/jump-game-ii/) greedy
 * implementation.
 * @details
 * Given a 0-indexed array where each element represents the maximum jump
 * length from that position, find the minimum number of jumps needed to reach
 * the last index. It is guaranteed that the last index is reachable.
 *
 * The current reachable range is explored in each pass. When that range ends,
 * the jump count is increased and the farthest reachable index becomes the next
 * range boundary.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */

#include <algorithm>  /// for std::max
#include <cassert>    /// for assert
#include <iostream>   /// for std::cout
#include <vector>     /// for std::vector

/**
 * @namespace
 * @brief Greedy Algorithms
 */
namespace greedy_algorithms {

/**
 * @brief Finds the minimum number of jumps needed to reach the last index.
 * @param nums array containing the maximum jump length from each index
 * @return minimum number of jumps
 */
int jump_game_ii(const std::vector<int>& nums) {
    if (nums.size() <= 1) {
        return 0;
    }

    int jumps = 0;
    size_t current_end = 0;
    size_t farthest = 0;

    for (size_t i = 0; i < nums.size() - 1; ++i) {
        farthest =
            std::max(farthest, i + static_cast<size_t>(nums[i]));

        if (i == current_end) {
            ++jumps;
            current_end = farthest;
        }
    }

    return jumps;
}

}  // namespace greedy_algorithms

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    assert(greedy_algorithms::jump_game_ii({2, 3, 1, 1, 4}) == 2);
    assert(greedy_algorithms::jump_game_ii({2, 3, 0, 1, 4}) == 2);
    assert(greedy_algorithms::jump_game_ii({1}) == 0);
    assert(greedy_algorithms::jump_game_ii({0}) == 0);
    assert(greedy_algorithms::jump_game_ii({1, 2, 3}) == 2);
    assert(greedy_algorithms::jump_game_ii({}) == 0);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();
    return 0;
}
