/**
 * @file
 * @brief Implementation to check whether a number is a
 * [power of two](https://en.wikipedia.org/wiki/Power_of_two).
 *
 * @details
 * Uses bit manipulation to determine whether a signed integer `n` is a power
 * of two in \f$O(1)\f$ time and \f$O(1)\f$ space.
 *
 * ### Algorithm
 * A positive integer is a power of two if and only if it has exactly one bit
 * set in its binary representation, which is equivalent to:
 * \f[n > 0 \land (n \mathbin{\&} (n - 1)) = 0\f]
 *
 * Non-positive integers (`n <= 0`) must be rejected before evaluating
 * `n - 1`: `0` has no set bits, negative numbers are not powers of two, and
 * `INT_MIN - 1` would trigger signed integer overflow (undefined behavior).
 *
 * For example:
 * - If `n = 32` (`100000`), `n - 1 = 31` (`011111`), and `32 & 31 == 0`
 *   (power of two).
 * - If `n = 23` (`10111`), `n - 1 = 22` (`10110`), and `23 & 22 == 22 != 0`
 *   (not a power of two).
 *
 * @author [Neha Hasija](https://github.com/neha-hasija17)
 * @author [Rijul.S](https://github.com/Rijul24)
 */

#include <cassert>   /// for assert
#include <iostream>  /// for IO operations
#include <limits>    /// for std::numeric_limits

/**
 * @namespace math::power_of_two
 * @brief Functions for checking powers of two
 */
namespace math::power_of_two {
/**
 * @brief Checks whether a given integer is a power of two
 * @param n value to check
 * @returns `true` if `n` is a positive power of two
 * @returns `false` if `n` is non-positive or not a power of two
 */
bool power_of_two(int n) {
    if (n <= 0) {
        return false;
    }

    return (n & (n - 1)) == 0;
}
}  // namespace math::power_of_two

/// @cond test
/**
 * @brief Self-test implementations
 */
static void test() {
    constexpr int kIntMin = std::numeric_limits<int>::min();
    constexpr int kIntMax = std::numeric_limits<int>::max();

    // Non-positive values and signed integer boundaries
    assert(math::power_of_two::power_of_two(0) == false);
    assert(math::power_of_two::power_of_two(-1) == false);
    assert(math::power_of_two::power_of_two(-2) == false);
    assert(math::power_of_two::power_of_two(-32) == false);
    assert(math::power_of_two::power_of_two(kIntMin) == false);
    assert(math::power_of_two::power_of_two(kIntMin + 1) == false);
    assert(math::power_of_two::power_of_two(kIntMax) == false);

    // All positive powers of two representable in `int`
    for (int p = 1;; p *= 2) {
        assert(math::power_of_two::power_of_two(p) == true);
        if (p >= 4) {
            assert(math::power_of_two::power_of_two(p - 1) == false);
            assert(math::power_of_two::power_of_two(p + 1) == false);
        }
        if (p > kIntMax / 2) {
            break;
        }
    }

    // Selected positive non-powers of two (including original test cases)
    assert(math::power_of_two::power_of_two(3) == false);
    assert(math::power_of_two::power_of_two(5) == false);
    assert(math::power_of_two::power_of_two(6) == false);
    assert(math::power_of_two::power_of_two(23) == false);
    assert(math::power_of_two::power_of_two(232) == false);

    std::cout << "All test cases have successfully passed!\n";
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
