/**
 * @file
 * @brief Iterative [modular
 * exponentiation](https://en.wikipedia.org/wiki/Modular_exponentiation)
 * algorithm.
 * @details Computes \f$a^b \bmod c\f$ iteratively using binary exponentiation
 * (exponentiation by squaring) with overflow-safe modular multiplication for
 * 64-bit unsigned integers.
 *
 * Example:
 * \f$4^3 \bmod 5 = (4 \cdot 4 \cdot 4) \bmod 5
 * = ((4 \bmod 5) \cdot ((4 \cdot 4) \bmod 5)) \bmod 5
 * = (4 \cdot 1) \bmod 5 = 4\f$.
 *
 * - Time complexity: \f$O(\log b)\f$ (with constant-bounded 64-bit
 *   overflow-safe modular multiplication; \f$O(\log b \cdot \log c)\f$ bit
 *   operations in general).
 * - Space complexity: \f$O(1)\f$
 *
 * @author [Shri2206](https://github.com/Shri2206)
 */

#include <cassert>    // for assert
#include <cstdint>    // for std::uint64_t
#include <iostream>   // for std::cout
#include <stdexcept>  // for std::invalid_argument

/**
 * @namespace math::modular_exponentiation
 * @brief Iterative modular exponentiation algorithms.
 */
namespace math::modular_exponentiation {

/**
 * @brief Computes `(a * b) % mod` without overflowing `std::uint64_t`.
 * @param a first operand
 * @param b second operand
 * @param mod modulus (must be greater than zero)
 * @returns `(a * b) % mod`
 * @throws std::invalid_argument if `mod == 0`
 */
constexpr std::uint64_t multiply_mod(std::uint64_t a, std::uint64_t b,
                                     std::uint64_t mod) {
    if (mod == 0) {
        throw std::invalid_argument("Modulus must be greater than zero.");
    }

    a %= mod;
    b %= mod;
    std::uint64_t result = 0;

    while (b > 0 && a > 0) {
        if ((b & std::uint64_t{1}) != 0) {
            if (a >= mod - result) {
                result -= mod - a;
            } else {
                result += a;
            }
        }
        b >>= 1U;
        if (b > 0) {
            if (a >= mod - a) {
                a -= mod - a;
            } else {
                a += a;
            }
        }
    }

    return result;
}

/**
 * @brief Calculates `base` raised to exponent `exp` modulo `mod` iteratively.
 * @param base unsigned 64-bit integer base
 * @param exp unsigned 64-bit integer exponent
 * @param mod unsigned 64-bit integer modulus (must be greater than zero)
 * @returns `(base^exp) % mod`
 * @throws std::invalid_argument if `mod == 0`
 */
constexpr std::uint64_t power(std::uint64_t base, std::uint64_t exp,
                              std::uint64_t mod) {
    if (mod == 0) {
        throw std::invalid_argument("Modulus must be greater than zero.");
    }
    if (mod == 1) {
        return 0;
    }
    if (exp == 0) {
        return 1;
    }

    base %= mod;
    if (base == 0) {
        return 0;
    }

    std::uint64_t result = 1;
    while (exp > 0) {
        if ((exp & std::uint64_t{1}) != 0) {
            result = multiply_mod(result, base, mod);
        }
        exp >>= 1U;
        if (exp > 0) {
            base = multiply_mod(base, base, mod);
        }
    }

    return result;
}

}  // namespace math::modular_exponentiation

/// @cond test
/**
 * @brief Self-test implementations for modular exponentiation.
 * @returns void
 */
static void test() {
    using math::modular_exponentiation::multiply_mod;
    using math::modular_exponentiation::power;

    // Classic test cases
    assert(power(2, 5, 13) == 6);
    assert(power(14, 7, 15) == 14);
    assert(power(8, 15, 41) == 32);
    assert(power(27, 2, 5) == 4);
    assert(power(7, 3, 6) == 1);
    assert(power(4, 3, 5) == 4);

    // Edge cases: mod == 1, exp == 0, base == 0 (or divisible by mod)
    assert(power(0, 0, 1) == 0);
    assert(power(2, 0, 1) == 0);
    assert(power(2, 100, 1) == 0);
    assert(power(0, 0, 5) == 1);
    assert(power(5, 0, 5) == 1);
    assert(power(0, 5, 13) == 0);
    assert(power(26, 5, 13) == 0);

    // Overflow-safety test cases with moduli > 2^32 (including max 64-bit)
    constexpr std::uint64_t large_mod_1 = 1000000000000000003ULL;
    assert(power(1000000007ULL, 1000000009ULL, large_mod_1) ==
           287471026241043214ULL);

    constexpr std::uint64_t largest_64bit_prime = 18446744073709551557ULL;
    constexpr std::uint64_t max_uint64 = 18446744073709551615ULL;
    assert(power(1234567890123456789ULL, 9876543210987654321ULL,
                 largest_64bit_prime) == 4526273660121770907ULL);
    assert(power(max_uint64, max_uint64, largest_64bit_prime) ==
           4959809447704153900ULL);
    assert(power(max_uint64 - 1, max_uint64, max_uint64) == max_uint64 - 1);
    assert(power(largest_64bit_prime - 1, largest_64bit_prime - 1,
                 largest_64bit_prime) == 1);
    assert(power(2, largest_64bit_prime - 1, largest_64bit_prime) == 1);
    assert(power(3, 9223372036854775807ULL, 9223372036854775783ULL) ==
           847288609443ULL);

    // Compile-time constexpr evaluation check
    constexpr std::uint64_t constexpr_val = power(2, 10, 1000);
    assert(constexpr_val == 24);

    // Zero modulus must throw std::invalid_argument
    bool power_threw_on_zero_mod = false;
    try {
        (void)power(2, 5, 0);
    } catch (const std::invalid_argument&) {
        power_threw_on_zero_mod = true;
    }
    assert(power_threw_on_zero_mod == true);

    bool multiply_threw_on_zero_mod = false;
    try {
        (void)multiply_mod(2, 5, 0);
    } catch (const std::invalid_argument&) {
        multiply_threw_on_zero_mod = true;
    }
    assert(multiply_threw_on_zero_mod == true);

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
