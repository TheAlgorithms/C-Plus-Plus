/**
 * @file
 * @brief Compute the sum of [least common
 * multiples](https://en.wikipedia.org/wiki/Least_common_multiple):
 * \f$\sum_{i=1}^{n} \mathrm{LCM}(i, n)\f$.
 * @details Given a positive integer \f$n \ge 1\f$, this algorithm calculates
 * \f[
 *   \sum_{i=1}^{n} \mathrm{LCM}(i, n)
 *   = \frac{n}{2} \left(1 + \sum_{d \mid n} d \cdot \varphi(d)\right),
 * \f]
 * where \f$\varphi(d)\f$ is [Euler's totient
 * function](https://en.wikipedia.org/wiki/Euler%27s_totient_function).
 *
 * The implementation uses a totient sieve to compute \f$\varphi(k)\f$ for
 * \f$1 \le k \le n\f$ and then accumulates divisor sums
 * \f$\sum_{d \mid j} d \cdot \varphi(d)\f$ for \f$1 \le j \le n\f$. Division by
 * 2 is performed before the final multiplication to avoid unnecessary
 * intermediate overflow: when \f$n\f$ is even, \f$n / 2\f$ is exact; when
 * \f$n\f$ is odd, every divisor \f$d > 1\f$ is odd so \f$\varphi(d)\f$ is even,
 * making \f$1 + \sum_{d \mid n} d \cdot \varphi(d)\f$ even.
 *
 * Throws `std::invalid_argument` for \f$n = 0\f$ and `std::overflow_error` if
 * an intermediate value or the result exceeds `std::uint64_t`.
 *
 * Example: for \f$n = 5\f$,
 * \f$\mathrm{LCM}(1,5)+\mathrm{LCM}(2,5)+\mathrm{LCM}(3,5)+\mathrm{LCM}(4,5)+\mathrm{LCM}(5,5)
 * = 5+10+15+20+5 = 55\f$.
 *
 * Time complexity: \f$O(n \log n)\f$
 * Space complexity: \f$O(n)\f$
 *
 * @author [Chesta Mittal](https://github.com/chestamittal)
 */

#include <cassert>    // for assert
#include <cstddef>    // for std::size_t
#include <cstdint>    // for std::uint64_t
#include <iostream>   // for std::cout
#include <limits>     // for std::numeric_limits
#include <numeric>    // for std::lcm
#include <stdexcept>  // for std::invalid_argument, std::overflow_error
#include <vector>     // for std::vector

/**
 * @namespace math::lcm_sum
 * @brief Algorithms for computing \f$\sum_{i=1}^{n} \mathrm{LCM}(i, n)\f$.
 */
namespace math::lcm_sum {
/**
 * @brief Add two unsigned 64-bit integers with overflow checking.
 * @param lhs First operand.
 * @param rhs Second operand.
 * @returns `lhs + rhs`.
 * @throws std::overflow_error if the sum exceeds `std::uint64_t`.
 */
std::uint64_t checked_add(std::uint64_t lhs, std::uint64_t rhs) {
    if (lhs > std::numeric_limits<std::uint64_t>::max() - rhs) {
        throw std::overflow_error("addition overflow in lcm_sum");
    }
    return lhs + rhs;
}

/**
 * @brief Multiply two unsigned 64-bit integers with overflow checking.
 * @param lhs First operand.
 * @param rhs Second operand.
 * @returns `lhs * rhs`.
 * @throws std::overflow_error if the product exceeds `std::uint64_t`.
 */
std::uint64_t checked_mul(std::uint64_t lhs, std::uint64_t rhs) {
    if (lhs != 0 && rhs > std::numeric_limits<std::uint64_t>::max() / lhs) {
        throw std::overflow_error("multiplication overflow in lcm_sum");
    }
    return lhs * rhs;
}

/**
 * @brief Compute \f$\sum_{i=1}^{n} \mathrm{LCM}(i, n)\f$ using an Euler
 * totient sieve.
 * @param num Positive integer \f$n \ge 1\f$.
 * @returns Sum of LCMs from \f$i = 1\f$ to `num`.
 * @throws std::invalid_argument if `num == 0`.
 * @throws std::overflow_error if the computation overflows `std::uint64_t` or
 * `num` cannot be indexed safely.
 */
std::uint64_t lcm_sum(std::uint64_t num) {
    if (num == 0) {
        throw std::invalid_argument("input must be at least 1");
    }

    constexpr std::uint64_t k_max_u64 =
        std::numeric_limits<std::uint64_t>::max();
    // For num >= 2, LCM(num - 1, num) + LCM(num, num) = num^2 <= lcm_sum(num).
    if (num > 1 && num > k_max_u64 / num) {
        throw std::overflow_error("LCM sum exceeds uint64_t range");
    }
    if (num >= std::numeric_limits<std::size_t>::max()) {
        throw std::overflow_error("input exceeds maximum addressable size");
    }

    const auto limit = static_cast<std::size_t>(num);
    std::vector<std::uint64_t> euler_totient(limit + 1, 0);
    std::vector<std::uint64_t> sum_of_euler_totient(limit + 1, 0);

    for (std::size_t i = 1; i <= limit; ++i) {
        euler_totient[i] = static_cast<std::uint64_t>(i);
    }

    // Apply Euler's totient sieve. Dividing before multiplying cannot overflow
    // because euler_totient[j] decreases strictly and stays <= j.
    for (std::size_t i = 2; i <= limit; ++i) {
        if (euler_totient[i] == static_cast<std::uint64_t>(i)) {
            const auto prime = static_cast<std::uint64_t>(i);
            for (std::size_t j = i; j <= limit; j += i) {
                euler_totient[j] = (euler_totient[j] / prime) * (prime - 1);
            }
        }
    }

    // Accumulate sum_{d | j} d * phi(d) for each 1 <= j <= num.
    for (std::size_t i = 1; i <= limit; ++i) {
        const std::uint64_t term =
            checked_mul(euler_totient[i], static_cast<std::uint64_t>(i));
        for (std::size_t j = i; j <= limit; j += i) {
            sum_of_euler_totient[j] =
                checked_add(sum_of_euler_totient[j], term);
        }
    }

    const std::uint64_t numerator = checked_add(sum_of_euler_totient[limit], 1);
    const std::uint64_t first = (num % 2 == 0) ? numerator : numerator / 2;
    const std::uint64_t second = (num % 2 == 0) ? num / 2 : num;
    return checked_mul(first, second);
}
}  // namespace math::lcm_sum

/// @cond test
/**
 * @brief Brute-force reference implementation using `std::lcm`.
 * @param num Positive integer \f$n \ge 1\f$.
 * @returns Exact sum \f$\sum_{i=1}^{n} \mathrm{LCM}(i, n)\f$.
 */
[[maybe_unused]] static std::uint64_t brute_force_lcm_sum(std::uint64_t num) {
    std::uint64_t total = 0;
    for (std::uint64_t i = 1; i <= num; ++i) {
        total += std::lcm(i, num);
    }
    return total;
}

/**
 * @brief Check whether invoking `fn` throws exception type `Exception`.
 * @tparam Exception Expected exception type.
 * @tparam Callable Zero-argument callable type.
 * @param fn Callable to invoke.
 * @returns `true` if `Exception` is thrown
 * @returns `false` otherwise
 */
template <typename Exception, typename Callable>
static bool throws_exception(const Callable& fn) {
    try {
        fn();
    } catch (const Exception&) {
        return true;
    }
    return false;
}

/**
 * @brief Self-test implementations.
 * @returns `void`
 */
static void test() {
    // Known reference values (including original cases plus n = 1, 12, 100).
    assert(math::lcm_sum::lcm_sum(1) == 1);
    assert(math::lcm_sum::lcm_sum(2) == 4);
    assert(math::lcm_sum::lcm_sum(5) == 55);
    assert(math::lcm_sum::lcm_sum(10) == 320);
    assert(math::lcm_sum::lcm_sum(11) == 616);
    assert(math::lcm_sum::lcm_sum(12) == 468);
    assert(math::lcm_sum::lcm_sum(15) == 1110);
    assert(math::lcm_sum::lcm_sum(100) == 286600);
    assert(math::lcm_sum::lcm_sum(1000) == 279952000);

    // Cross-check against brute-force std::lcm for all 1 <= n <= 60.
    for (std::uint64_t n = 1; n <= 60; ++n) {
        assert(math::lcm_sum::lcm_sum(n) == brute_force_lcm_sum(n));
    }

    // Invalid input check.
    assert((throws_exception<std::invalid_argument>(
               []() { (void)math::lcm_sum::lcm_sum(0); })) == true);

    // Overflow checks on lcm_sum and arithmetic helpers.
    [[maybe_unused]] constexpr std::uint64_t k_max_u64 =
        std::numeric_limits<std::uint64_t>::max();
    assert((throws_exception<std::overflow_error>(
               []() { (void)math::lcm_sum::lcm_sum(k_max_u64); })) == true);
    assert((throws_exception<std::overflow_error>(
               []() { (void)math::lcm_sum::lcm_sum(4294967296ULL); })) == true);

    assert(math::lcm_sum::checked_add(0, k_max_u64) == k_max_u64);
    assert(math::lcm_sum::checked_add(k_max_u64 - 1, 1) == k_max_u64);
    assert((throws_exception<std::overflow_error>([]() {
               (void)math::lcm_sum::checked_add(k_max_u64, 1);
           })) == true);

    assert(math::lcm_sum::checked_mul(0, k_max_u64) == 0);
    assert(math::lcm_sum::checked_mul(1, k_max_u64) == k_max_u64);
    assert((throws_exception<std::overflow_error>([]() {
               (void)math::lcm_sum::checked_mul(k_max_u64 / 2 + 1, 2);
           })) == true);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function.
 * @returns 0 on exit.
 */
int main() {
    test();  // execute the tests
    return 0;
}
/// @endcond
