/**
 * @file
 * @brief C++ implementation of [exponentiation by
 * squaring](https://en.wikipedia.org/wiki/Exponentiation_by_squaring) (binary
 * exponentiation), both recursively and iteratively.
 * @details
 * Computes \f$a^b\f$ for signed 64-bit integers with non-negative exponent
 * \f$b\f$ by decomposing \f$b\f$ in binary. Compared to the naive \f$O(b)\f$
 * repeated-multiplication approach, binary exponentiation performs at most
 * \f$O(\log b)\f$ multiplications.
 *
 * Example: \f$10\f$ in base 2 is \f$1010_2\f$:
 * \f{eqnarray*}{
 * 2^{10_{10}} &=& 2^{1010_2} = 2^8 \cdot 2^2 \\
 * 2^1 &=& 2 \\
 * 2^2 &=& (2^1)^2 = 4 \\
 * 2^4 &=& (2^2)^2 = 16 \\
 * 2^8 &=& (2^4)^2 = 256 \\
 * \f}
 * Thus \f$2^{10} = 2^8 \cdot 2^2 = 1024\f$, skipping \f$2^1\f$ and \f$2^4\f$.
 *
 * By convention for discrete integer exponentiation, \f$a^0 = 1\f$ (including
 * \f$0^0 = 1\f$). Negative exponents throw `std::invalid_argument`, and
 * intermediate or final results that overflow `std::int64_t` throw
 * `std::overflow_error`.
 *
 * Complexity:
 * - Iterative:
 *   - Time complexity: \f$O(\log b)\f$
 *   - Space complexity: \f$O(1)\f$
 * - Recursive:
 *   - Time complexity: \f$O(\log b)\f$
 *   - Space complexity: \f$O(\log b)\f$ (call stack depth)
 *
 * @author [Mann Mehta](https://github.com/mann2108)
 * @author [Krishna Vedala](https://github.com/kvedala)
 * @author [VildanWW](https://github.com/VildanWW)
 */

#include <cassert>    /// for assert
#include <cstdint>    /// for std::int64_t
#include <iostream>   /// for std::cout
#include <limits>     /// for std::numeric_limits
#include <stdexcept>  /// for std::invalid_argument, std::overflow_error

/**
 * @namespace math
 * @brief Mathematical algorithms
 */
namespace math {
/**
 * @namespace binary_exponent
 * @brief Functions for binary exponentiation (exponentiation by squaring)
 */
namespace binary_exponent {
/**
 * @brief Multiplies two signed 64-bit integers with overflow checking.
 * @param lhs left-hand operand
 * @param rhs right-hand operand
 * @returns exact product \f$\text{lhs} \cdot \text{rhs}\f$
 * @throws std::overflow_error if the product cannot fit in `std::int64_t`
 */
std::int64_t checked_multiply(std::int64_t lhs, std::int64_t rhs) {
    constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();
    constexpr std::int64_t kMin = std::numeric_limits<std::int64_t>::min();

    if (lhs == 0 || rhs == 0) {
        return 0;
    }
    if (lhs > 0 && rhs > 0) {
        if (lhs > kMax / rhs) {
            throw std::overflow_error("Integer overflow in exponentiation");
        }
        return lhs * rhs;
    }
    if (lhs > 0 && rhs < 0) {
        if (rhs < kMin / lhs) {
            throw std::overflow_error("Integer overflow in exponentiation");
        }
        return lhs * rhs;
    }
    if (lhs < 0 && rhs > 0) {
        if (lhs < kMin / rhs) {
            throw std::overflow_error("Integer overflow in exponentiation");
        }
        return lhs * rhs;
    }
    // Both lhs and rhs are negative; kMax / rhs cannot overflow because
    // kMax > -kMin - 1, so kMax / (-1) == -kMax is well-defined.
    if (lhs < kMax / rhs) {
        throw std::overflow_error("Integer overflow in exponentiation");
    }
    return lhs * rhs;
}

/**
 * @brief Recursive binary exponentiation computing \f$a^b\f$.
 * @details
 * Time complexity: \f$O(\log b)\f$
 * Space complexity: \f$O(\log b)\f$ due to recursion stack depth.
 * @param base base \f$a\f$
 * @param exponent non-negative exponent \f$b\f$
 * @returns \f$a^b\f$ (with \f$a^0 = 1\f$, including \f$0^0 = 1\f$)
 * @throws std::invalid_argument if `exponent` is negative
 * @throws std::overflow_error if the result overflows `std::int64_t`
 */
std::int64_t binary_exponent_recursive(std::int64_t base,
                                       std::int64_t exponent) {
    if (exponent < 0) {
        throw std::invalid_argument("Exponent must be non-negative");
    }
    if (exponent == 0) {
        return 1;
    }
    if (exponent == 1) {
        return base;
    }
    const std::int64_t half = binary_exponent_recursive(base, exponent / 2);
    const std::int64_t squared = checked_multiply(half, half);
    if ((exponent & 1) == 1) {
        return checked_multiply(squared, base);
    }
    return squared;
}

/**
 * @brief Iterative binary exponentiation computing \f$a^b\f$.
 * @details
 * Time complexity: \f$O(\log b)\f$
 * Space complexity: \f$O(1)\f$
 * @param base base \f$a\f$
 * @param exponent non-negative exponent \f$b\f$
 * @returns \f$a^b\f$ (with \f$a^0 = 1\f$, including \f$0^0 = 1\f$)
 * @throws std::invalid_argument if `exponent` is negative
 * @throws std::overflow_error if the result overflows `std::int64_t`
 */
std::int64_t binary_exponent_iterative(std::int64_t base,
                                       std::int64_t exponent) {
    if (exponent < 0) {
        throw std::invalid_argument("Exponent must be non-negative");
    }
    std::int64_t result = 1;
    while (exponent > 0) {
        if ((exponent & 1) == 1) {
            result = checked_multiply(result, base);
        }
        exponent /= 2;
        if (exponent > 0) {
            base = checked_multiply(base, base);
        }
    }
    return result;
}
}  // namespace binary_exponent
}  // namespace math

/// @cond test
/**
 * @brief Helper to assert whether a callable throws an exception of type E.
 * @tparam E expected exception type
 * @tparam Callable zero-argument callable type
 * @param fn callable to invoke
 * @returns true if invoking `fn` throws `E`, false otherwise
 */
template <typename E, typename Callable>
static bool throws_exception(Callable&& fn) {
    try {
        (void)fn();
    } catch (const E&) {
        return true;
    }
    return false;
}

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    namespace be = math::binary_exponent;
    constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();
    constexpr std::int64_t kMin = std::numeric_limits<std::int64_t>::min();

    // Base cases: exponent == 0 (including 0^0 == 1) and exponent == 1.
    assert(be::binary_exponent_recursive(2, 0) == 1);
    assert(be::binary_exponent_iterative(2, 0) == 1);
    assert(be::binary_exponent_recursive(0, 0) == 1);
    assert(be::binary_exponent_iterative(0, 0) == 1);
    assert(be::binary_exponent_recursive(kMin, 0) == 1);
    assert(be::binary_exponent_iterative(kMin, 0) == 1);
    assert(be::binary_exponent_recursive(7, 1) == 7);
    assert(be::binary_exponent_iterative(7, 1) == 7);
    assert(be::binary_exponent_recursive(kMin, 1) == kMin);
    assert(be::binary_exponent_iterative(kMin, 1) == kMin);

    // Zero, positive, and negative bases.
    assert(be::binary_exponent_recursive(0, 5) == 0);
    assert(be::binary_exponent_iterative(0, 5) == 0);
    assert(be::binary_exponent_recursive(0, kMax) == 0);
    assert(be::binary_exponent_iterative(0, kMax) == 0);
    assert(be::binary_exponent_recursive(1, kMax) == 1);
    assert(be::binary_exponent_iterative(1, kMax) == 1);
    assert(be::binary_exponent_recursive(-1, kMax) == -1);
    assert(be::binary_exponent_iterative(-1, kMax) == -1);
    assert(be::binary_exponent_recursive(-1, kMax - 1) == 1);
    assert(be::binary_exponent_iterative(-1, kMax - 1) == 1);
    assert(be::binary_exponent_recursive(2, 3) == 8);
    assert(be::binary_exponent_iterative(2, 3) == 8);
    assert(be::binary_exponent_recursive(2, 10) == 1024);
    assert(be::binary_exponent_iterative(2, 10) == 1024);
    assert(be::binary_exponent_recursive(3, 13) == 1594323);
    assert(be::binary_exponent_iterative(3, 13) == 1594323);
    assert(be::binary_exponent_recursive(-2, 3) == -8);
    assert(be::binary_exponent_iterative(-2, 3) == -8);
    assert(be::binary_exponent_recursive(-2, 4) == 16);
    assert(be::binary_exponent_iterative(-2, 4) == 16);

    // 64-bit boundary values without overflow.
    constexpr std::int64_t kTwoTo62 = std::int64_t{1} << 62;
    assert(be::binary_exponent_recursive(2, 62) == kTwoTo62);
    assert(be::binary_exponent_iterative(2, 62) == kTwoTo62);
    assert(be::binary_exponent_recursive(-2, 63) == kMin);
    assert(be::binary_exponent_iterative(-2, 63) == kMin);

    // Negative exponents must throw std::invalid_argument.
    assert(throws_exception<std::invalid_argument>(
               []() { return be::binary_exponent_recursive(2, -1); }) == true);
    assert(throws_exception<std::invalid_argument>(
               []() { return be::binary_exponent_iterative(2, -1); }) == true);
    assert(throws_exception<std::invalid_argument>(
               []() { return be::binary_exponent_recursive(5, kMin); }) ==
           true);
    assert(throws_exception<std::invalid_argument>(
               []() { return be::binary_exponent_iterative(5, kMin); }) ==
           true);

    // Overflowing products must throw std::overflow_error.
    assert(throws_exception<std::overflow_error>(
               []() { return be::binary_exponent_recursive(2, 63); }) == true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::binary_exponent_iterative(2, 63); }) == true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::binary_exponent_recursive(-2, 64); }) ==
           true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::binary_exponent_iterative(-2, 64); }) ==
           true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::binary_exponent_recursive(kMin, 2); }) ==
           true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::binary_exponent_iterative(kMin, 2); }) ==
           true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::checked_multiply(kMin, -1); }) == true);
    assert(throws_exception<std::overflow_error>(
               []() { return be::checked_multiply(-1, kMin); }) == true);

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
