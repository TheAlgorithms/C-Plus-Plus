/**
 * @file
 * @brief Faster computation for \f$a^b\f$ using [exponentiation by
 * squaring](https://en.wikipedia.org/wiki/Exponentiation_by_squaring)
 * @details Computes \f$a^b\f$ by repeatedly squaring the base and halving the
 * exponent instead of performing \f$|b|\f$ multiplications:
 * 1. If \f$b = 0\f$: \f$a^0 = 1\f$.
 * 2. If \f$b < 0\f$: \f$a^b = \frac{1}{a^{-b}}\f$.
 * 3. If \f$b\f$ is even: \f$a^b = \left(a^{b/2}\right)^2\f$.
 * 4. If \f$b\f$ is odd: \f$a^b = \left(a^{(b-1)/2}\right)^2 \cdot a\f$.
 *
 * Examples:
 * - \f$2^{10} = (2^5)^2 = 1024\f$
 * - \f$2^{-3} = \frac{1}{2^3} = 0.125\f$
 *
 * Note: bases are promoted to IEEE 754 `double` before squaring to match
 * `std::pow` semantics and avoid integer overflow/truncation; integer bases
 * with magnitude greater than \f$2^{53}\f$ may lose low-order precision.
 *
 * Time complexity: \f$O(\log n)\f$
 * Space complexity: \f$O(1)\f$ (for the iterative implementation;
 * \f$O(\log n)\f$ recursion stack for the recursive implementation)
 *
 * @author [Rohit Pandey](https://github.com/Rohit-Pandey10)
 */

#include <algorithm>    // for std::max
#include <cassert>      // for assert
#include <cmath>        // for std::abs, copysign, isinf, pow, signbit
#include <cstdint>      // for std::int64_t, std::uint64_t
#include <iostream>     // for std::cout
#include <limits>       // for std::numeric_limits
#include <type_traits>  // for std::is_arithmetic_v

/**
 * @namespace math::fast_power
 * @brief Fast exponentiation (exponentiation by squaring) algorithms.
 */
namespace math::fast_power {

/**
 * @brief Returns the unsigned magnitude \f$|b|\f$ without signed overflow.
 * @details Avoids undefined behavior when \f$b\f$ is
 * `std::numeric_limits<std::int64_t>::min()`.
 * @param exponent Signed 64-bit exponent
 * @returns Unsigned magnitude of `exponent`
 */
constexpr std::uint64_t exponent_magnitude(std::int64_t exponent) {
    if (exponent < 0) {
        return static_cast<std::uint64_t>(-(exponent + 1)) + 1ULL;
    }
    return static_cast<std::uint64_t>(exponent);
}

/**
 * @brief Applies reciprocal handling for negative exponents safely.
 * @details Preserves the sign of underflowed zero when inverting \f$a^{|b|}\f$
 * (e.g., \f$(-0.5)^b\f$ for a very negative odd exponent returns
 * \f$-\infty\f$).
 * @param magnitude Computed value of \f$a^{|b|}\f$
 * @param negative_exp True if the original exponent was negative
 * @returns Final value of \f$a^b\f$
 */
inline double apply_exponent_sign(double magnitude, bool negative_exp) {
    if (!negative_exp) {
        return magnitude;
    }
    if (magnitude == 0.0) {
        return std::copysign(std::numeric_limits<double>::infinity(),
                             magnitude);
    }
    return 1.0 / magnitude;
}

/**
 * @brief Recursive helper computing \f$a^{exp}\f$ for non-negative `exp`.
 * @param base Base value promoted to `double`
 * @param exp Non-negative exponent
 * @returns \f$base^{exp}\f$
 */
inline double fast_power_recursive_non_negative(double base,
                                                std::uint64_t exp) {
    if (exp == 0) {
        return 1.0;
    }
    const double half = fast_power_recursive_non_negative(base, exp >> 1U);
    if ((exp & 1U) == 0) {
        return half * half;
    }
    return half * half * base;
}

/**
 * @brief Iterative helper computing \f$a^{exp}\f$ for non-negative `exp`.
 * @param base Base value promoted to `double`
 * @param exp Non-negative exponent
 * @returns \f$base^{exp}\f$
 */
inline double fast_power_linear_non_negative(double base, std::uint64_t exp) {
    double result = 1.0;
    double current = base;
    std::uint64_t remaining = exp;
    while (remaining > 0) {
        if ((remaining & 1U) == 1U) {
            result *= current;
        }
        remaining >>= 1U;
        if (remaining > 0) {
            current *= current;
        }
    }
    return result;
}

/**
 * @brief Recursive implementation of exponentiation by squaring for
 * \f$a^b\f$.
 * @details Supports zero, positive, and negative exponents (including
 * `std::numeric_limits<std::int64_t>::min()`). Promotes the base to `double`
 * before squaring to avoid intermediate integer overflow and truncation.
 * Returns positive infinity when `a == 0` and `b < 0`, matching IEEE 754
 * floating-point semantics (`std::pow(0, b)`).
 * Time complexity: \f$O(\log |b|)\f$
 * Space complexity: \f$O(\log |b|)\f$ (recursion stack)
 * @tparam T Arithmetic type for the base
 * @param a Base value
 * @param b Integer exponent
 * @returns \f$a^b\f$ as a `double`
 */
template <typename T>
double fast_power_recursive(T a, std::int64_t b) {
    static_assert(std::is_arithmetic_v<T>, "Base type T must be arithmetic.");
    if (b == 0) {
        return 1.0;
    }
    const auto base = static_cast<double>(a);
    if (base == 0.0) {
        return (b < 0) ? std::numeric_limits<double>::infinity() : 0.0;
    }
    const std::uint64_t exp = exponent_magnitude(b);
    const double magnitude = fast_power_recursive_non_negative(base, exp);
    return apply_exponent_sign(magnitude, b < 0);
}

/**
 * @brief Iterative implementation of exponentiation by squaring for
 * \f$a^b\f$.
 * @details Supports zero, positive, and negative exponents (including
 * `std::numeric_limits<std::int64_t>::min()`). Promotes the base to `double`
 * before squaring to avoid intermediate signed integer overflow. Returns
 * positive infinity when `a == 0` and `b < 0`, matching IEEE 754
 * floating-point semantics (`std::pow(0, b)`).
 * Time complexity: \f$O(\log |b|)\f$
 * Space complexity: \f$O(1)\f$
 * @tparam T Arithmetic type for the base
 * @param a Base value
 * @param b Integer exponent
 * @returns \f$a^b\f$ as a `double`
 */
template <typename T>
double fast_power_linear(T a, std::int64_t b) {
    static_assert(std::is_arithmetic_v<T>, "Base type T must be arithmetic.");
    if (b == 0) {
        return 1.0;
    }
    const auto base = static_cast<double>(a);
    if (base == 0.0) {
        return (b < 0) ? std::numeric_limits<double>::infinity() : 0.0;
    }
    const std::uint64_t exp = exponent_magnitude(b);
    const double magnitude = fast_power_linear_non_negative(base, exp);
    return apply_exponent_sign(magnitude, b < 0);
}

}  // namespace math::fast_power

/// @cond test

/**
 * @brief Checks approximate floating-point equality, handling infinities.
 * @param lhs Left-hand value
 * @param rhs Right-hand value
 * @param rel_eps Relative/absolute tolerance
 * @returns `true` if `lhs` and `rhs` match within tolerance
 * @returns `false` otherwise
 */
static bool approx_equal(double lhs, double rhs, double rel_eps = 1e-12) {
    if (std::isinf(lhs) || std::isinf(rhs)) {
        return std::isinf(lhs) && std::isinf(rhs) &&
               (std::signbit(lhs) == std::signbit(rhs));
    }
    const double scale = std::max({1.0, std::abs(lhs), std::abs(rhs)});
    return std::abs(lhs - rhs) <= rel_eps * scale;
}

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    // Exhaustive deterministic integer grid including zero and negatives.
    for (std::int64_t a = -10; a <= 10; ++a) {
        for (std::int64_t b = -10; b <= 10; ++b) {
            const double expected =
                (a == 0 && b < 0)
                    ? std::numeric_limits<double>::infinity()
                    : std::pow(static_cast<double>(a), static_cast<double>(b));
            assert(approx_equal(math::fast_power::fast_power_recursive(a, b),
                                expected) == true);
            assert(approx_equal(math::fast_power::fast_power_linear(a, b),
                                expected) == true);
        }
    }

    // Zero exponent (b == 0).
    assert(math::fast_power::fast_power_recursive(0, 0) == 1.0);
    assert(math::fast_power::fast_power_linear(0, 0) == 1.0);
    assert(math::fast_power::fast_power_recursive(2.5, 0) == 1.0);
    assert(math::fast_power::fast_power_linear(2.5, 0) == 1.0);
    assert(math::fast_power::fast_power_recursive(-7, 0) == 1.0);
    assert(math::fast_power::fast_power_linear(-7, 0) == 1.0);

    // Unit exponent (b == 1).
    assert(math::fast_power::fast_power_recursive(0, 1) == 0.0);
    assert(math::fast_power::fast_power_linear(0, 1) == 0.0);
    assert(math::fast_power::fast_power_recursive(-7, 1) == -7.0);
    assert(math::fast_power::fast_power_linear(-7, 1) == -7.0);
    assert(math::fast_power::fast_power_recursive(3.5, 1) == 3.5);
    assert(math::fast_power::fast_power_linear(3.5, 1) == 3.5);

    // Zero base with positive and negative exponents.
    assert(math::fast_power::fast_power_recursive(0, 5) == 0.0);
    assert(math::fast_power::fast_power_linear(0, 5) == 0.0);
    assert(std::isinf(math::fast_power::fast_power_recursive(0, -5)) == true);
    assert(std::signbit(math::fast_power::fast_power_recursive(0, -5)) ==
           false);
    assert(std::isinf(math::fast_power::fast_power_linear(0, -5)) == true);
    assert(std::signbit(math::fast_power::fast_power_linear(0, -5)) == false);

    // Larger powers that previously truncated or overflowed int base.
    assert(math::fast_power::fast_power_recursive(2, 32) == 4294967296.0);
    assert(math::fast_power::fast_power_linear(2, 32) == 4294967296.0);
    assert(math::fast_power::fast_power_recursive(2, 40) == 1099511627776.0);
    assert(math::fast_power::fast_power_linear(2, 40) == 1099511627776.0);
    assert(math::fast_power::fast_power_recursive(3, 25) == 847288609443.0);
    assert(math::fast_power::fast_power_linear(3, 25) == 847288609443.0);

    // Floating-point bases and negative exponents.
    assert(math::fast_power::fast_power_recursive(2.5, 3) == 15.625);
    assert(math::fast_power::fast_power_linear(2.5, 3) == 15.625);
    assert(approx_equal(math::fast_power::fast_power_recursive(2.5, -2),
                        0.16) == true);
    assert(approx_equal(math::fast_power::fast_power_linear(2.5, -2), 0.16) ==
           true);
    assert(math::fast_power::fast_power_recursive(0.5F, 4) == 0.0625);
    assert(math::fast_power::fast_power_linear(0.5F, 4) == 0.0625);
    assert(math::fast_power::fast_power_recursive(0.5F, -4) == 16.0);
    assert(math::fast_power::fast_power_linear(0.5F, -4) == 16.0);

    assert(math::fast_power::fast_power_recursive(10, -3) == 1.0 / 1000.0);
    assert(math::fast_power::fast_power_linear(10, -3) == 1.0 / 1000.0);

    // Extreme std::int64_t exponents (no INT64_MIN negation UB).
    constexpr std::int64_t min_exp = std::numeric_limits<std::int64_t>::min();
    constexpr std::int64_t max_exp = std::numeric_limits<std::int64_t>::max();
    assert(math::fast_power::fast_power_recursive(1, min_exp) == 1.0);
    assert(math::fast_power::fast_power_linear(1, min_exp) == 1.0);
    assert(math::fast_power::fast_power_recursive(1, max_exp) == 1.0);
    assert(math::fast_power::fast_power_linear(1, max_exp) == 1.0);
    assert(math::fast_power::fast_power_recursive(-1, min_exp) == 1.0);
    assert(math::fast_power::fast_power_linear(-1, min_exp) == 1.0);
    assert(math::fast_power::fast_power_recursive(-1, min_exp + 1) == -1.0);
    assert(math::fast_power::fast_power_linear(-1, min_exp + 1) == -1.0);
    assert(math::fast_power::fast_power_recursive(-1, max_exp) == -1.0);
    assert(math::fast_power::fast_power_linear(-1, max_exp) == -1.0);
    assert(math::fast_power::fast_power_recursive(2.0, min_exp) == 0.0);
    assert(math::fast_power::fast_power_linear(2.0, min_exp) == 0.0);
    assert(std::isinf(math::fast_power::fast_power_recursive(0.5, min_exp)) ==
           true);
    assert(std::signbit(math::fast_power::fast_power_recursive(0.5, min_exp)) ==
           false);
    assert(std::isinf(math::fast_power::fast_power_linear(0.5, min_exp)) ==
           true);
    assert(std::signbit(math::fast_power::fast_power_linear(0.5, min_exp)) ==
           false);
    assert(std::isinf(math::fast_power::fast_power_recursive(
               -0.5, min_exp + 1)) == true);
    assert(std::signbit(math::fast_power::fast_power_recursive(
               -0.5, min_exp + 1)) == true);
    assert(std::isinf(math::fast_power::fast_power_linear(-0.5, min_exp + 1)) ==
           true);
    assert(std::signbit(
               math::fast_power::fast_power_linear(-0.5, min_exp + 1)) == true);
    assert(std::isinf(math::fast_power::fast_power_recursive(2.0, max_exp)) ==
           true);
    assert(std::isinf(math::fast_power::fast_power_linear(2.0, max_exp)) ==
           true);

    // Distinct arithmetic template types.
    const std::int32_t i32_base = 5;
    const std::uint64_t u64_base = 4ULL;
    assert(math::fast_power::fast_power_recursive(i32_base, 3) == 125.0);
    assert(math::fast_power::fast_power_linear(i32_base, 3) == 125.0);
    assert(math::fast_power::fast_power_recursive(u64_base, 4) == 256.0);
    assert(math::fast_power::fast_power_linear(u64_base, 4) == 256.0);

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
