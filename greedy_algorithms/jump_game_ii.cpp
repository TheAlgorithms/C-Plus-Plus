/**
 * @file
 * @brief [Jump Game II](https://leetcode.com/problems/jump-game-ii/) greedy
 * implementation.
 * @details
 * Given a 0-indexed array where each element represents the maximum jump
 * length from that position, find the minimum number of jumps needed to reach
 * the last index. Jump lengths must be non-negative.
 *
 * The current reachable range is explored in each pass. When that range ends,
 * the jump count is increased and the farthest reachable index becomes the next
 * range boundary.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */

#include <algorithm>  /// for std::max, std::any_of
#include <cassert>    /// for assert
#include <cstddef>    /// for std::size_t
#include <iostream>   /// for std::cout
#include <optional>   /// for std::optional
#include <stdexcept>  /// for std::invalid_argument
#include <vector>     /// for std::vector

/**
 * @namespace greedy_algorithms
 * @brief Greedy Algorithms
 */
namespace greedy_algorithms {

/**
 * @brief Finds the minimum number of jumps needed to reach the last index.
 * @param nums array containing the maximum jump length from each index
 * @return minimum number of jumps, or std::nullopt if the last index is
 * unreachable
 * @throws std::invalid_argument if any jump length is negative
 */
std::optional<int> jump_game_ii(const std::vector<int>& nums) {
    if (std::any_of(nums.begin(), nums.end(), [](int x) { return x < 0; })) {
        throw std::invalid_argument("jump lengths must be non-negative");
    }
    if (nums.size() <= 1) {
        return 0;
    }

    int jumps = 0;
    std::size_t current_end = 0;
    std::size_t farthest = 0;

    for (std::size_t i = 0; i < nums.size() - 1; ++i) {
        farthest = std::max(farthest, i + static_cast<std::size_t>(nums[i]));

        if (i == current_end) {
            if (farthest <= i) {
                return std::nullopt;  // cannot move past this index
            }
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
    assert(!greedy_algorithms::jump_game_ii({0, 1}).has_value());

    bool threw = false;
    try {
        greedy_algorithms::jump_game_ii({-1, 1});
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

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
