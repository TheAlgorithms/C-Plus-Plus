/**
 * @file
 * @brief Compute the greatest common divisor of two integers using
 * *recursive form* of
 * [Euclidean algorithm](https://en.wikipedia.org/wiki/Euclidean_algorithm)
 *
 * @see gcd_iterative_euclidean.cpp, gcd_of_n_numbers.cpp
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

/**
 * @brief Mathematical algorithms
 * @namespace math
 */
namespace math {
/**
 * @brief Compute the GCD using the identity gcd(a, b) = gcd(b, a % b).
 * @param num1 First positive integer.
 * @param num2 Second positive integer.
 * @return The greatest common divisor of both inputs.
 * @throws std::domain_error if either argument is nonpositive.
 */
int gcd(int num1, int num2) {
    if (num1 <= 0 || num2 <= 0) {
        throw std::domain_error("Euclidean algorithm domain is for ints > 0");
    }

    const int remainder = num1 % num2;
    return remainder == 0 ? num2 : gcd(num2, remainder);
}
}  // namespace math

/// @cond test
/** @brief Check valid pairs and both argument positions for domain errors. */
static void test() {
    assert(math::gcd(120, 7) == 1);
    assert(math::gcd(312, 221) == 13);
    assert(math::gcd(221, 312) == 13);
    assert(math::gcd(9, 9) == 9);
    assert(math::gcd(1000000000, 2) == 2);
    for (int invalid : {-1, 0}) {
        try {
            math::gcd(invalid, 5);
            assert(false);
        } catch (const std::domain_error &) {
            // Expected for a nonpositive first argument.
        }
        try {
            math::gcd(5, invalid);
            assert(false);
        } catch (const std::domain_error &) {
            // Expected for a nonpositive second argument.
        }
    }
}

/**
 * @brief Run the tests and print example greatest common divisors.
 */
int main() {
    test();
    std::cout << "gcd of 120,7 is " << (math::gcd(120, 7)) << '\n';
    std::cout << "gcd of 312,221 is " << (math::gcd(312, 221)) << '\n';
    std::cout << "gcd of 289,204 is " << (math::gcd(289, 204)) << '\n';
    return 0;
}
/// @endcond
