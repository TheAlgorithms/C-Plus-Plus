/**
 * @file
 * @brief Program to check if a number is an [Armstrong/Narcissistic
 * number](https://en.wikipedia.org/wiki/Narcissistic_number) in decimal system.
 *
 * @details
 * An Armstrong number (or [Narcissistic
 * number](https://en.wikipedia.org/wiki/Narcissistic_number)) is a non-negative
 * integer that equals the sum of its own digits each raised to the power of the
 * total number of digits.
 *
 * Let \f$n\f$ be a non-negative integer in base \f$b > 1\f$. The narcissistic
 * function \f$F_b : \mathbb{N} \to \mathbb{N}\f$ is defined as:
 * \f[
 *     F_b(n) = \sum_{i=0}^{k-1} d_i^k
 * \f]
 * where \f$k = \lfloor \log_b n \rfloor + 1\f$ is the number of digits in base
 * \f$b\f$ (with \f$k = 1\f$ for \f$n = 0\f$), and
 * \f$d_i = \frac{(n \bmod b^{i+1}) - (n \bmod b^i)}{b^i}\f$ is the \f$i\f$-th
 * digit. A number \f$n\f$ is Armstrong if \f$F_b(n) = n\f$.
 *
 * This implementation uses exact integer exponentiation by squaring with
 * overflow checks instead of floating-point `std::pow`.
 *
 * Time complexity: \f$O(d \log d)\f$ where \f$d\f$ is the number of decimal
 * digits (\f$O(\log n \log \log n)\f$).
 * Space complexity: \f$O(1)\f$.
 *
 * @author [Neeraj Cherkara](https://github.com/iamnambiar)
 */

#include <cassert>   /// for assert
#include <cstdint>   /// for std::int64_t, std::uint64_t
#include <iostream>  /// for std::cout
#include <limits>    /// for std::numeric_limits
#include <optional>  /// for std::optional

/**
 * @namespace math::armstrong_number
 * @brief Functions for checking Armstrong (narcissistic) numbers.
 */
namespace math::armstrong_number {

/// Base of the decimal number system.
constexpr std::uint64_t decimal_base = 10;

/**
 * @brief Calculate the total number of decimal digits in a non-negative
 * integer.
 * @param num Non-negative integer to inspect.
 * @return Total number of decimal digits (returns 1 for `num == 0`).
 */
std::uint64_t number_of_digits(std::uint64_t num) {
    if (num == 0) {
        return 1;
    }

    std::uint64_t total_digits = 0;
    while (num > 0) {
        num /= decimal_base;
        ++total_digits;
    }
    return total_digits;
}

/**
 * @brief Compute `base` raised to `exponent` exactly if it does not exceed
 * `limit`.
 * @param base Non-negative base value.
 * @param exponent Non-negative exponent value.
 * @param limit Maximum allowed result value to prevent overflow.
 * @return `base^exponent` if it is less than or equal to `limit`, otherwise
 * `std::nullopt`.
 */
std::optional<std::uint64_t> power_within_limit(std::uint64_t base,
                                                std::uint64_t exponent,
                                                std::uint64_t limit) {
    std::uint64_t result = 1;
    while (exponent > 0) {
        if ((exponent & 1U) == 1U) {
            if (base > 0 && result > limit / base) {
                return std::nullopt;
            }
            result *= base;
        }
        exponent >>= 1U;
        if (exponent > 0) {
            if (base > 0 && base > limit / base) {
                return std::nullopt;
            }
            base *= base;
        }
    }

    if (result > limit) {
        return std::nullopt;
    }
    return result;
}

/**
 * @brief Check whether a given integer is an Armstrong (narcissistic) number.
 * @param number Integer to be checked.
 * @return `true` if `number` is an Armstrong number.
 * @return `false` if `number` is negative or not an Armstrong number.
 */
bool is_armstrong(std::int64_t number) {
    if (number < 0) {
        return false;
    }

    const auto value = static_cast<std::uint64_t>(number);
    const std::uint64_t total_digits = number_of_digits(value);
    std::uint64_t sum = 0;
    std::uint64_t temp = value;

    for (std::uint64_t i = 0; i < total_digits; ++i) {
        const std::uint64_t digit = temp % decimal_base;
        const auto term = power_within_limit(digit, total_digits, value - sum);
        if (!term.has_value()) {
            return false;
        }
        sum += *term;
        temp /= decimal_base;
    }

    return sum == value;
}

}  // namespace math::armstrong_number

/// @cond test
/**
 * @brief Self-test implementations.
 * @returns void
 */
static void test() {
    // Digit count edge cases.
    assert(math::armstrong_number::number_of_digits(0) == 1);
    assert(math::armstrong_number::number_of_digits(9) == 1);
    assert(math::armstrong_number::number_of_digits(10) == 2);
    assert(math::armstrong_number::number_of_digits(153) == 3);
    assert(math::armstrong_number::number_of_digits(1741725) == 7);
    assert(math::armstrong_number::number_of_digits(static_cast<std::uint64_t>(
               std::numeric_limits<std::int64_t>::max())) == 19);

    // Exact power and overflow boundary checks.
    assert(math::armstrong_number::power_within_limit(0, 0, 1) ==
           std::optional<std::uint64_t>{1});
    assert(math::armstrong_number::power_within_limit(0, 0, 0) == std::nullopt);
    assert(math::armstrong_number::power_within_limit(0, 5, 0) ==
           std::optional<std::uint64_t>{0});
    assert(math::armstrong_number::power_within_limit(2, 10, 1024) ==
           std::optional<std::uint64_t>{1024});
    assert(math::armstrong_number::power_within_limit(2, 10, 1023) ==
           std::nullopt);
    assert(math::armstrong_number::power_within_limit(
               9, 19,
               static_cast<std::uint64_t>(
                   std::numeric_limits<std::int64_t>::max())) ==
           std::optional<std::uint64_t>{1350851717672992089ULL});
    assert(math::armstrong_number::power_within_limit(
               9, 21, std::numeric_limits<std::uint64_t>::max()) ==
           std::nullopt);

    // Zero and all single-digit numbers are Armstrong numbers.
    for (std::int64_t digit = 0; digit <= 9; ++digit) {
        assert(math::armstrong_number::is_armstrong(digit) == true);
    }

    // Known multi-digit Armstrong numbers.
    assert(math::armstrong_number::is_armstrong(153) == true);
    assert(math::armstrong_number::is_armstrong(370) == true);
    assert(math::armstrong_number::is_armstrong(371) == true);
    assert(math::armstrong_number::is_armstrong(407) == true);
    assert(math::armstrong_number::is_armstrong(1634) == true);
    assert(math::armstrong_number::is_armstrong(8208) == true);
    assert(math::armstrong_number::is_armstrong(9474) == true);
    assert(math::armstrong_number::is_armstrong(54748) == true);
    assert(math::armstrong_number::is_armstrong(92727) == true);
    assert(math::armstrong_number::is_armstrong(93084) == true);
    assert(math::armstrong_number::is_armstrong(548834) == true);
    assert(math::armstrong_number::is_armstrong(1741725) == true);
    assert(math::armstrong_number::is_armstrong(4210818) == true);
    assert(math::armstrong_number::is_armstrong(9800817) == true);
    assert(math::armstrong_number::is_armstrong(9926315) == true);
    assert(math::armstrong_number::is_armstrong(146511208) == true);
    assert(math::armstrong_number::is_armstrong(4679307774LL) == true);

    // Non-Armstrong numbers.
    assert(math::armstrong_number::is_armstrong(10) == false);
    assert(math::armstrong_number::is_armstrong(12) == false);
    assert(math::armstrong_number::is_armstrong(100) == false);
    assert(math::armstrong_number::is_armstrong(152) == false);
    assert(math::armstrong_number::is_armstrong(154) == false);
    assert(math::armstrong_number::is_armstrong(225) == false);
    assert(math::armstrong_number::is_armstrong(369) == false);
    assert(math::armstrong_number::is_armstrong(372) == false);
    assert(math::armstrong_number::is_armstrong(1633) == false);
    assert(math::armstrong_number::is_armstrong(1635) == false);
    assert(math::armstrong_number::is_armstrong(9475) == false);
    assert(math::armstrong_number::is_armstrong(999999999999999999LL) == false);

    // Negative numbers and extreme integer bounds.
    assert(math::armstrong_number::is_armstrong(-1) == false);
    assert(math::armstrong_number::is_armstrong(-23) == false);
    assert(math::armstrong_number::is_armstrong(-153) == false);
    assert(math::armstrong_number::is_armstrong(
               std::numeric_limits<std::int64_t>::min()) == false);
    assert(math::armstrong_number::is_armstrong(
               std::numeric_limits<std::int64_t>::max()) == false);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function.
 * @returns 0 on exit
 */
int main() {
    test();  // run self-test implementations
    return 0;
}
/// @endcond
