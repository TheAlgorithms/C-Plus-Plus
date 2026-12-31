/**
 * @file
 * @brief Minimum worst-case number of trials for the [Egg Dropping
 * Puzzle](https://en.wikipedia.org/wiki/Dynamic_programming#Egg_dropping_puzzle)
 * @details
 * Given n eggs and k floors, find the fewest drops that always identify the
 * critical floor: the highest floor from which an egg survives a drop. A
 * broken egg cannot be reused.
 *
 * Let dp[i][j] be the answer for i eggs and j floors. A drop from floor x
 * either breaks the egg (search the x - 1 floors below with i - 1 eggs) or
 * not (search the j - x floors above with i eggs). We pay for the worse
 * outcome and choose the best x:
 *
 * dp[i][j] = 1 + min_{1 <= x <= j} max(dp[i-1][x-1], dp[i][j-x])
 *
 * Base cases: dp[i][0] = 0, dp[i][1] = 1 and dp[1][j] = j (one egg forces a
 * floor-by-floor scan). k = 0 returns 0; n = 0 with k > 0 throws.
 *
 * Time complexity: O(nk^2). Space complexity: O(nk).
 * @author [Pallavi Chugh](https://github.com/pallavichugh)
 * @author [Pushpendra Uikey](https://github.com/PushpendraUikey)
 */

#include <algorithm>  /// for std::max, std::min
#include <cassert>    /// for assert
#include <cstdint>    /// for std::uint64_t
#include <iostream>   /// for IO operations
#include <stdexcept>  /// for std::invalid_argument
#include <vector>     /// for std::vector

/**
 * @namespace dynamic_programming
 * @brief Dynamic Programming algorithms
 */
namespace dynamic_programming {
/**
 * @namespace egg_dropping_puzzle
 * @brief Functions for the [Egg Dropping
 * Puzzle](https://en.wikipedia.org/wiki/Dynamic_programming#Egg_dropping_puzzle)
 */
namespace egg_dropping_puzzle {
/**
 * @brief Computes the minimum worst-case number of trials using bottom-up
 * dynamic programming
 * @param n number of eggs
 * @param k number of floors
 * @returns minimum number of trials that always finds the critical floor
 * @throws std::invalid_argument if n == 0 and k > 0
 */
std::uint64_t eggDrop(std::uint64_t n, std::uint64_t k) {
    if (n == 0 && k > 0) {
        throw std::invalid_argument(
            "Number of eggs cannot be zero when number of floors is greater "
            "than zero.");
    }
    if (k == 0) {
        return 0;  // No floors, no trials needed
    }

    // An optimal strategy never needs more than k drops (scan floor by floor),
    // so it can never break more than k eggs. Extra eggs change nothing,
    n = std::min(n, k);

    std::vector<std::vector<std::uint64_t>> eggFloor(
        n + 1, std::vector<std::uint64_t>(k + 1));

    for (std::uint64_t i = 1; i <= n; i++) {
        eggFloor[i][1] = 1;  // 1 floor: one drop decides it
        eggFloor[i][0] = 0;  // 0 floors: nothing to find
    }

    // Only one egg available
    for (std::uint64_t j = 1; j <= k; j++) {
        eggFloor[1][j] = j;
    }

    for (std::uint64_t i = 2; i <= n; i++) {
        for (std::uint64_t j = 2; j <= k; j++) {
            // Upper bound: a floor-by-floor scan always takes j drops
            eggFloor[i][j] = j;
            for (std::uint64_t x = 1; x <= j; x++) {
                // 1+max(eggBreak[one less egg, lower floors],
                //       eggDoesntBreak[same # of eggs, upper floors]);
                std::uint64_t result =
                    1 + std::max(eggFloor[i - 1][x - 1], eggFloor[i][j - x]);
                eggFloor[i][j] = std::min(eggFloor[i][j], result);
            }
        }
    }

    return eggFloor[n][k];
}

}  // namespace egg_dropping_puzzle
}  // namespace dynamic_programming

/// @cond test
/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    using dynamic_programming::egg_dropping_puzzle::eggDrop;

    // Known results: with 2 eggs, 8 drops cover at most 8+7+...+1 = 36 floors
    assert(eggDrop(2, 36) == 8);

    // Many eggs: the egg limit stops mattering and binary search is optimal,
    // ceil(log2(1000 + 1)) = 10. Also exercises rows i >= 3 of the DP table.
    assert(eggDrop(10, 1000) == 10);

    // One egg: every drop must be affordable, so scan floor by floor (k drops)
    assert(eggDrop(1, 10) == 10);

    // One floor: a single drop decides it
    assert(eggDrop(5, 1) == 1);

    // More eggs than floors: answer is the binary-search bound
    // ceil(log2(k + 1)), since t drops can tell apart at most 2^t outcomes.
    // UINT64_MAX eggs also checks that n + 1 does not overflow.
    assert(eggDrop(100, 10) == 4);
    assert(eggDrop(UINT64_MAX, 5) == 3);

    // No floors: nothing to find, so no drops (even with no eggs)
    assert(eggDrop(4, 0) == 0);
    assert(eggDrop(0, 0) == 0);

    // No eggs but floors left: no strategy exists, so the input is invalid
    bool thrown = false;
    try {
        eggDrop(0, 5);
    } catch (const std::invalid_argument &) {
        thrown = true;
    }
    assert(thrown);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();  // run self-test implementations
    return 0;
}
/// @endcond