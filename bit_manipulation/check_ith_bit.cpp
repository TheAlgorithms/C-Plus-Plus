/**
 * @file
 * @brief Check whether the ith bit of an unsigned integer is set.
 *
 * @details
 * Given an unsigned integer and a bit position i, determine
 * whether the ith bit is set using bitwise AND and left shift.
 *
 * Bit positions are zero-indexed from the right, with the
 * least significant bit at position 0.
 *
 * For example, number = 13 (1101 in binary) and i = 2 returns
 * true because the bit at position 2 is set.
 *
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 *
 * @author [Satyam Tolnure](https://github.com/satyamtolnure9696-spec)
 */

#include <cassert>    /// for assert
#include <cstdint>    /// for std::uint64_t
#include <iostream>   /// for std::cout
#include <limits>     /// for std::numeric_limits
#include <stdexcept>  /// for std::invalid_argument

/**
 * @namespace bit_manipulation
 * @brief Bit manipulation algorithms
 */
namespace bit_manipulation {

/**
 * @namespace check_ith_bit
 * @brief Functions for checking whether the ith bit is set
 */
namespace check_ith_bit {

/**
 * @brief Check whether the bit at position i is set.
 * @param number Unsigned integer to check
 * @param i Zero-based bit position from the right
 * @returns true if the ith bit is set, otherwise false
 * @throws std::invalid_argument if the bit position is out of range
 */
bool is_ith_bit_set(std::uint64_t number, std::uint64_t i) {
    // Prevent shifting beyond the width of the integer.
    if (i >= std::numeric_limits<std::uint64_t>::digits) {
        throw std::invalid_argument("Bit position out of range");
    }

    // Create a mask with only the ith bit set.
    const std::uint64_t mask = std::uint64_t{1} << i;

    // Check whether the corresponding bit in number is set.
    return (number & mask) != 0;
}

}  // namespace check_ith_bit
}  // namespace bit_manipulation

/// @cond test
/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    using bit_manipulation::check_ith_bit::is_ith_bit_set;

    // Test set and unset bits in 13 (1101).
    assert(is_ith_bit_set(13, 2));
    assert(!is_ith_bit_set(13, 1));

    // Test 10 (1010).
    assert(is_ith_bit_set(10, 3));
    assert(!is_ith_bit_set(10, 0));

    // Test zero.
    assert(!is_ith_bit_set(0, 0));
    assert(!is_ith_bit_set(0, 63));

    // Test the least significant bit.
    assert(is_ith_bit_set(1, 0));

    // Test the most significant bit of a 64-bit integer.
    assert(is_ith_bit_set(std::uint64_t{1} << 63, 63));

    // Test an integer with all bits set.
    assert(is_ith_bit_set(std::numeric_limits<std::uint64_t>::max(), 42));

    // Test out-of-range bit positions.
    try {
        is_ith_bit_set(10, 64);
        assert(false);
    } catch (const std::invalid_argument&) {
        // Expected exception.
    }

    try {
        is_ith_bit_set(10, 100);
        assert(false);
    } catch (const std::invalid_argument&) {
        // Expected exception.
    }

    std::cout << "All test cases successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on successful execution
 */
int main() {
    test();
    return 0;
}
/// @endcond
