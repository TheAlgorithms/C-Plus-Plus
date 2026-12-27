/**
 * @file
 * @brief Implementation to
 * [Check whether the ith bit of a number is set or not]
 * (https://www.geeksforgeeks.org/check-whether-k-th-bit-set-not/)
 *
 * @details
 * We are given a number N and a position i. Our task is to check whether the
 * ith bit of N is set (1) or not (0). Positions are 0-indexed, starting from
 * the least significant (rightmost) bit.
 *
 * Explanation:
 *
 * N = 10 = 01010, i = 3
 * 1 << 3 = 01000
 * 01010 & 01000 = 01000, which is non-zero, so the 3rd bit is set.
 *
 * Time Complexity: O(1)
 * Space complexity: O(1)
 * @author Roshan
 */
#include <cassert>   /// for assert
#include <cstdint>   /// for fixed-width integer types
#include <iostream>  /// for IO operations

/**
 * @namespace bit_manipulation
 * @brief Bit manipulation algorithms
 */
namespace bit_manipulation {
/**
 * @namespace check_ith_bit
 * @brief Functions to check whether the ith bit is set
 */
namespace check_ith_bit {
/**
 * @brief Checks whether the ith bit of a number is set
 * @param N is the number to be checked
 * @param i is the 0-indexed bit position, from the right
 * @returns true if the bit is set, false if it is not set or if i is out of
 * range (i >= 64)
 */
bool isIthBitSet(std::int64_t N, std::uint32_t i) {
    if (i >= 64) {  // shifting by 64 or more is undefined behaviour
        return false;
    }
    // 1ULL keeps the shift 64-bit and unsigned, so i = 63 is safe
    return (static_cast<std::uint64_t>(N) & (1ULL << i)) != 0;
}
}  // namespace check_ith_bit
}  // namespace bit_manipulation

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    using bit_manipulation::check_ith_bit::isIthBitSet;

    // 10 = 1010
    assert(isIthBitSet(10, 1));
    assert(isIthBitSet(10, 3));
    assert(!isIthBitSet(10, 0));
    assert(!isIthBitSet(10, 2));
    // zero has no set bits
    assert(!isIthBitSet(0, 0));
    // -1 has all 64 bits set
    assert(isIthBitSet(-1, 63));
    // highest bit of a positive number is not set
    assert(!isIthBitSet(INT64_MAX, 63));
    // a bit beyond the 32-bit range
    assert(isIthBitSet(1LL << 40, 40));
    // out of range position
    assert(!isIthBitSet(-1, 64));
    std::cout << "All test cases successfully passed!" << std::endl;
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();  // run self-test implementations
    return 0;
}