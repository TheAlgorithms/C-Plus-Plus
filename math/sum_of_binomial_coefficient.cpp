/**
 * @file
 * @brief Algorithm to find the sum of [binomial
 * coefficients](https://en.wikipedia.org/wiki/Binomial_coefficient#Sums_of_the_binomial_coefficients)
 * of a given non-negative integer.
 * @details
 * Given a non-negative integer \f$n\f$, the task is to find the sum of binomial
 * coefficients: \f$\binom{n}{0} + \binom{n}{1} + \dots + \binom{n}{n}\f$.
 * By the binomial theorem (or induction), this sum equals \f$2^n\f$.
 * Uses an unsigned 64-bit shift (`uint64_t{1} << n`) and throws
 * `std::overflow_error` when \f$n \ge 64\f$ since \f$2^n\f$ cannot fit in
 * `uint64_t`.
 * @author [muskan0719](https://github.com/muskan0719)
 */

#include <cassert>    /// for assert
#include <cstdint>    /// for uint64_t
#include <iostream>   /// for std::cout
#include <stdexcept>  /// for std::overflow_error

/**
 * @namespace math::sum_of_binomial_coefficient
 * @brief Functions for computing sums of binomial coefficients
 */
namespace math::sum_of_binomial_coefficient {

/**
 * @brief Calculates the sum of binomial coefficients for a given `n`.
 * @param n non-negative integer exponent (must be less than 64)
 * @throws std::overflow_error if `n >= 64` (result exceeds `uint64_t` range)
 * @returns sum of binomial coefficients (`2^n`)
 */
uint64_t binomialCoeffSum(uint64_t n) {
    if (n >= 64) {
        throw std::overflow_error(
            "Result exceeds 64-bit unsigned integer range for n >= 64");
    }
    return (uint64_t{1} << n);
}

}  // namespace math::sum_of_binomial_coefficient

/// @cond test
/**
 * @brief Self-test implementations for `binomialCoeffSum`.
 */
static void test() {
    using math::sum_of_binomial_coefficient::binomialCoeffSum;

    // Base cases
    assert(binomialCoeffSum(0) == 1ULL);
    assert(binomialCoeffSum(1) == 2ULL);

    // Original test cases
    assert(binomialCoeffSum(2) == 4ULL);
    assert(binomialCoeffSum(3) == 8ULL);
    assert(binomialCoeffSum(4) == 16ULL);
    assert(binomialCoeffSum(5) == 32ULL);
    assert(binomialCoeffSum(7) == 128ULL);

    // Boundary values that previously triggered 32-bit signed shift UB
    assert(binomialCoeffSum(30) == (uint64_t{1} << 30));
    assert(binomialCoeffSum(31) == (uint64_t{1} << 31));
    assert(binomialCoeffSum(32) == (uint64_t{1} << 32));
    assert(binomialCoeffSum(62) == (uint64_t{1} << 62));
    assert(binomialCoeffSum(63) == (uint64_t{1} << 63));

    // Overflow guard for n >= 64
    for (uint64_t n : {uint64_t{64}, uint64_t{65}, uint64_t{100}}) {
        bool threw = false;
        try {
            (void)binomialCoeffSum(n);
        } catch (const std::overflow_error&) {
            threw = true;
        }
        assert(threw);
    }

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();  // execute the tests
    return 0;
}
/// @endcond
