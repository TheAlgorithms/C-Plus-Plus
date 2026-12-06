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
 * dp[i][j] = 1 + min_{1 <= x <= j} max(dp[i-1][x-1], dp[i][j-x]) .
 *
 * Base cases: dp[i][0] = 0, dp[i][1] = 1 and dp[1][j] = j (one egg forces a
 * floor-by-floor scan). k = 0 returns 0; n = 0 with k > 0 throws.
 *
 * Time complexity: O(nk^2). Space complexity: O(nk).
 * @author [Pallavi Chugh](https://github.com/pallavichugh)
 * @author [Pushpendra Uikey](https://github.com/PushpendraUikey)
 */

#include <algorithm>  /// for std::max
#include <climits>    /// for INT_MAX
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
int eggDrop(std::uint64_t n, std::uint64_t k) {
    if (n == 0 && k > 0) {
        throw std::invalid_argument(
            "Number of eggs cannot be zero when number of floors is greater "
            "than zero.");
    }
    if (k == 0) {
        return 0;  // No floors, no trials needed
    }

    std::vector<std::vector<int> > eggFloor(n + 1, std::vector<int>(k + 1));

    int result;

    for (int i = 1; i <= n; i++) {
        eggFloor[i][1] = 1;  // n eggs..1 Floor
        eggFloor[i][0] = 0;  // n eggs..0 Floor
    }

    // Only one egg available
    for (int j = 1; j <= k; j++) {
        eggFloor[1][j] = j;
    }

    for (int i = 2; i <= n; i++) {
        for (int j = 2; j <= k; j++) {
            eggFloor[i][j] = INT_MAX;
            for (int x = 1; x <= j; x++) {
                // 1+max(eggBreak[one less egg, lower floors],
                //       eggDoesntBreak[same # of eggs, upper floors]);
                result =
                    1 + std::max(eggFloor[i - 1][x - 1], eggFloor[i][j - x]);
                if (result < eggFloor[i][j])
                    eggFloor[i][j] = result;
            }
        }
    }

    return eggFloor[n][k];
}

}  // namespace egg_dropping_puzzle
}  // namespace dynamic_programming

int main() {
    int n, k;
    std::cout << "Enter number of eggs and floors: ";
    std::cin >> n >> k;
    std::cout << "Minimum number of trials in worst case: "
              << dynamic_programming::egg_dropping_puzzle::eggDrop(n, k)
              << std::endl;
    return 0;
}
