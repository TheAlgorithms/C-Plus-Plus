/**
 * @file
 * @brief Compute [double
 * factorial](https://en.wikipedia.org/wiki/Double_factorial): \f$n!!\f$
 *
 * Double factorial of a non-negative integer `n`, is defined as the product of
 * all the integers from 1 to n that have the same parity (odd or even) as n.
 * <br/>It is also called as semifactorial of a number and is denoted by
 * \f$n!!\f$
 */

#include <cassert>
#include <cstdint>
#include <iostream>

namespace math {
/** Compute double factorial using iterative method
 * @param n the number whose double factorial is calculated.
 * @pre n <= 33 so the result fits in uint64_t.
 * @return the calculated double factorial.
 */
uint64_t double_factorial_iterative(uint64_t n) {
    uint64_t res = 1;
    for (uint64_t i = n; i > 1; i -= 2) {
        res *= i;
    }
    return res;
}

/**
 * @brief Compute double factorial using the recursive method.
 * @param n The number whose double factorial is calculated.
 * @return The calculated double factorial.
 *
 * @pre n <= 33 so the result fits in uint64_t.
 */
uint64_t double_factorial_recursive(uint64_t n) {
    if (n <= 1) {
        return 1;
    }
    return n * double_factorial_recursive(n - 2);
}
}  // namespace math

/** Wrapper to run tests using both recursive and iterative implementations.
 * The checks are only valid in debug builds due to the use of `assert()`
 * statements.
 * \param [in] n number to check double factorial for
 * \param [in] expected expected result
 */
static void test(uint64_t n, uint64_t expected) {
    assert(math::double_factorial_iterative(n) == expected);
    assert(math::double_factorial_recursive(n) == expected);
}

/**
 * @brief Verify even and odd products up to the 64-bit limit.
 */
static void tests() {
    test(1, 1);
    test(2, 2);
    test(8, 384);
    // Largest even and odd inputs whose double factorials fit in uint64_t.
    test(32, 1371195958099968000ULL);
    test(33, 6332659870762850625ULL);

    std::cout << "Test 1:\t n=5\t...";
    test(5, 15);
    std::cout << "passed\n";

    std::cout << "Test 2:\t n=15\t...";
    test(15, 2027025);
    std::cout << "passed\n";

    std::cout << "Test 3:\t n=0\t...";
    test(0, 1);
    std::cout << "passed\n";
}

/**
 * Main function
 */
int main() {
    tests();
    return 0;
}
