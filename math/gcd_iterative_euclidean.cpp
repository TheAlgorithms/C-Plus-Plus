/**
 * @file
 * @brief Compute the greatest common divisor of two integers using
 * *iterative form* of
 * [Euclidean algorithm](https://en.wikipedia.org/wiki/Euclidean_algorithm)
 *
 * @see gcd_recursive_euclidean.cpp, gcd_of_n_numbers.cpp
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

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

    while (num2 != 0) {
        const int remainder = num1 % num2;
        num1 = num2;
        num2 = remainder;
    }
    return num1;
}

/** @brief Check valid pairs and both argument positions for domain errors. */
static void test() {
    assert(gcd(120, 7) == 1);
    assert(gcd(312, 221) == 13);
    assert(gcd(221, 312) == 13);
    assert(gcd(9, 9) == 9);
    assert(gcd(1000000000, 2) == 2);
    for (int invalid : {-1, 0}) {
        try {
            gcd(invalid, 5);
            assert(false);
        } catch (const std::domain_error &) {
            // Expected for a nonpositive first argument.
        }
        try {
            gcd(5, invalid);
            assert(false);
        } catch (const std::domain_error &) {
            // Expected for a nonpositive second argument.
        }
    }
}

/**
 * Main function
 */
int main() {
    test();
    std::cout << "gcd of 120,7 is " << (gcd(120, 7)) << std::endl;
    try {
        std::cout << "gcd of -120,10 is " << gcd(-120, 10) << std::endl;
    } catch (const std::domain_error &e) {
        std::cout << "Error handling was successful" << std::endl;
    }
    std::cout << "gcd of 312,221 is " << (gcd(312, 221)) << std::endl;
    std::cout << "gcd of 289,204 is " << (gcd(289, 204)) << std::endl;

    return 0;
}
