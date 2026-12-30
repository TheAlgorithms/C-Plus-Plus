/**
 * @file
 * @brief Calculate the length of the [longest bitonic
 * subsequence](https://en.wikipedia.org/wiki/Longest_increasing_subsequence#Longest_bitonic_subsequence)
 * in an array
 *
 * @details
 * A bitonic subsequence is a subsequence that first strictly increases and then
 * strictly decreases. Either the increasing or the decreasing part may be empty,
 * so a strictly increasing or a strictly decreasing subsequence is also bitonic.
 *
 * The algorithm computes two dynamic programming tables:
 * 1. `increasing[i]`: the length of the longest strictly increasing subsequence
 *    ending at index `i`.
 * 2. `decreasing[i]`: the length of the longest strictly decreasing subsequence
 *    starting at index `i`.
 *
 * For every index `i` treated as the peak of the bitonic subsequence, the total
 * length is `increasing[i] + decreasing[i] - 1`, because the peak element is
 * counted in both tables. The answer is the maximum of this value over all
 * indices.
 *
 * Time complexity: O(n^2)
 * Space complexity: O(n)
 *
 * @author [hhxpoint](https://github.com/hhxpoint)
 */

#include <cassert>   /// for assert
#include <cstdint>   /// for std::uint64_t
#include <iostream>  /// for IO operations
#include <vector>    /// for std::vector

/**
 * @namespace dynamic_programming
 * @brief Dynamic Programming algorithms
 */
namespace dynamic_programming {
/**
 * @brief Calculate the length of the longest bitonic subsequence
 * @param a the array used to calculate the longest bitonic subsequence
 * @returns the length of the longest bitonic subsequence of `a`
 */
uint64_t longestBitonicSubsequence(const std::vector<uint64_t> &a) {
    const uint64_t n = a.size();
    if (n == 0) {
        return 0;
    }

    // increasing[i] is the length of the longest strictly increasing
    // subsequence of a[0..i] that ends at index i.
    std::vector<uint64_t> increasing(n, 1);
    for (uint64_t i = 0; i < n; ++i) {
        for (uint64_t j = 0; j < i; ++j) {
            if (a[i] > a[j] && increasing[i] < increasing[j] + 1) {
                increasing[i] = increasing[j] + 1;
            }
        }
    }

    // decreasing[i] is the length of the longest strictly decreasing
    // subsequence of a[i..n-1] that starts at index i.
    std::vector<uint64_t> decreasing(n, 1);
    for (uint64_t i = n; i-- > 0;) {
        for (uint64_t j = i + 1; j < n; ++j) {
            if (a[i] > a[j] && decreasing[i] < decreasing[j] + 1) {
                decreasing[i] = decreasing[j] + 1;
            }
        }
    }

    // Index i is the peak of the bitonic subsequence. It is counted in both
    // tables, so it must be subtracted once.
    uint64_t result = 0;
    for (uint64_t i = 0; i < n; ++i) {
        const uint64_t total = increasing[i] + decreasing[i] - 1;
        if (total > result) {
            result = total;
        }
    }
    return result;
}
}  // namespace dynamic_programming

/// @cond TEST

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    // Bitonic: {1, 2, 10, 5, 2, 1}
    assert(dynamic_programming::longestBitonicSubsequence({1, 11, 2, 10, 4, 5, 2, 1}) == 6);

    // Strictly increasing: the decreasing part is empty.
    assert(dynamic_programming::longestBitonicSubsequence({1, 2, 3, 4, 5}) == 5);

    // Strictly decreasing: the increasing part is empty.
    assert(dynamic_programming::longestBitonicSubsequence({5, 4, 3, 2, 1}) == 5);

    // All elements are equal: no two distinct elements can be chained, so the
    // answer is a single element.
    assert(dynamic_programming::longestBitonicSubsequence({1, 1, 1}) == 1);

    // Single element.
    assert(dynamic_programming::longestBitonicSubsequence({7}) == 1);

    // Empty array.
    assert(dynamic_programming::longestBitonicSubsequence({}) == 0);

    // Peak in the middle: {3, 7, 9, 6, 2, 1}
    assert(dynamic_programming::longestBitonicSubsequence({12, 3, 10, 7, 9, 6, 2, 1}) == 6);

    // Classic bitonic mountain: the whole array is bitonic.
    assert(dynamic_programming::longestBitonicSubsequence({10, 20, 30, 40, 30, 20, 10}) == 7);

    // Duplicated prefix before the mountain.
    assert(dynamic_programming::longestBitonicSubsequence({2, 2, 2, 3, 1}) == 3);

    std::cout << "Self-test implementations passed!\n";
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
