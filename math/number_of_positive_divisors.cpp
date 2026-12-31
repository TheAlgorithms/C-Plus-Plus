/**
 * @file
 * @brief C++ Program to calculate the number of positive divisors
 *
 * This algorithm uses the prime factorization approach.
 * Any positive integer can be written as a product of its prime factors.
 * <br/>Let \f$N = p_1^{e_1} \times p_2^{e_2} \times\cdots\times p_k^{e_k}\f$
 * where \f$p_1,\, p_2,\, \dots,\, p_k\f$ are distinct prime factors of \f$N\f$
 *and \f$e_1,\, e_2,\, \dots,\, e_k\f$ are respective positive integer
 *exponents. <br/>Each positive divisor of \f$N\f$ is in the form
 * \f$p_1^{g_1}\times p_2^{g_2}\times\cdots\times p_k^{g_k}\f$
 * where \f$0\le g_i\le e_i\f$ are integers for all \f$1\le i\le k\f$.
 * <br/>Finally, there are \f$(e_1+1) \times (e_2+1)\times\cdots\times
 *(e_k+1)\f$ positive divisors of \f$N\f$ since we can choose every \f$g_i\f$
 * independently.
 *
 * Example:
 * <br/>\f$N = 36 = (3^2 \cdot 2^2)\f$
 * <br/>\f$\mbox{number_of_positive_divisors}(36) = (2+1) \cdot (2+1) = 9\f$.
 * <br/>list of positive divisors of 36 = 1, 2, 3, 4, 6, 9, 12, 18, 36.
 *
 * A number and its negative have the same positive divisors.
 **/

#include <cassert>
#include <cstdint>
#include <limits>

namespace math {
/**
 * @brief Compute the number of positive divisors.
 * @param n number to compute divisors for
 * @returns The number of positive divisors of n. For zero, this example
 * keeps the original return value 1 for compatibility, although every
 * positive integer divides zero.
 */
int number_of_positive_divisors(int n) {
    // Widen before negating so the magnitude of INT_MIN is representable.
    int64_t remaining = n;
    if (remaining < 0) {
        remaining = -remaining;
    }

    int number_of_divisors = 1;

    for (int64_t i = 2; i <= remaining / i; ++i) {
        // Smaller prime factors have already been divided out.
        int prime_exponent = 0;
        while (remaining % i == 0) {
            prime_exponent++;
            remaining /= i;
        }
        number_of_divisors *= prime_exponent + 1;
    }
    if (remaining > 1) {
        // A remaining prime has exponent one and doubles the count.
        number_of_divisors *= 2;
    }

    return number_of_divisors;
}
}  // namespace math

/**
 * @brief Check negative inputs, integer limits and composite numbers.
 */
static void tests() {
    assert(math::number_of_positive_divisors(0) == 1);
    assert(math::number_of_positive_divisors(std::numeric_limits<int>::min()) ==
           std::numeric_limits<int>::digits + 1);
    assert(math::number_of_positive_divisors(2147483647) == 2);
    assert(math::number_of_positive_divisors(36) == 9);
    assert(math::number_of_positive_divisors(-36) == 9);
    assert(math::number_of_positive_divisors(1) == 1);
    assert(math::number_of_positive_divisors(2011) == 2);  // 2011 is a prime
    assert(math::number_of_positive_divisors(756) ==
           24);  // 756 = 2^2 * 3^3 * 7
}

/**
 * @brief Run the divisor count tests.
 */
int main() {
    tests();
    return 0;
}
