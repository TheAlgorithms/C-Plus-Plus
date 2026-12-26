/**
 * Copyright 2020 @author tjgurwara99
 * @file
 *
 * @brief Compute the least common multiple using the Euclidean algorithm.
 */

#include <cassert>
#include <iostream>

/**
 * @brief Compute the greatest common divisor by Euclidean division.
 * @param x First nonnegative integer.
 * @param y Second nonnegative integer.
 * @return The GCD, or zero if both arguments are zero.
 */
unsigned int gcd(unsigned int x, unsigned int y) {
    return y == 0 ? x : gcd(y, x % y);
}

/**
 * @brief Divide by the GCD before multiplying to avoid intermediate overflow.
 * @param x First nonnegative integer.
 * @param y Second nonnegative integer.
 * @return Zero if either input is zero, otherwise the least common multiple.
 * @pre The result must fit in an unsigned int.
 */
unsigned int lcm(unsigned int x, unsigned int y) {
    if (x == 0 || y == 0) {
        return 0;
    }
    return x / gcd(x, y) * y;
}

/** @brief Check zero, coprime, divisible and large equal inputs. */
static void tests() {
    assert(lcm(0, 0) == 0);
    assert(lcm(0, 7) == 0);
    assert(lcm(7, 0) == 0);
    assert(lcm(5, 10) == 10);
    assert(lcm(2, 3) == 6);
    assert(lcm(987654321, 987654321) == 987654321);
}

/**
 * Main function
 */
int main() {
    tests();
    std::cout << "LCM of 5 and 10 is " << lcm(5, 10) << std::endl;
    return 0;
}
