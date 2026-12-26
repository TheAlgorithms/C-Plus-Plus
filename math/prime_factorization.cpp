/**
 * @file
 * @brief Prime factorization of positive integers
 */
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

namespace math {
using Factors = std::vector<std::pair<int, int>>;

/**
 * @brief Find the prime divisors of a positive integer using a sieve.
 * @param num Number to factor.
 * @return Pairs of prime factors and exponents in ascending prime order.
 * @details Every composite has a prime divisor at most its square root.
 * Sieve only that range and divide out each prime completely. Any remaining
 * factor greater than one must itself be prime.
 */
Factors prime_factorization(int num) {
    int limit = 1;
    while (limit + 1 <= num / (limit + 1)) {
        ++limit;
    }
    std::vector<bool> composite(limit + 1, false);
    Factors factors;
    for (int p = 2; p <= limit && p <= num / p; ++p) {
        if (composite[p]) {
            continue;
        }
        for (int multiple = p * p; multiple <= limit; multiple += p) {
            composite[multiple] = true;
        }
        int count = 0;
        while (num % p == 0) {
            num /= p;
            ++count;
        }
        if (count > 0) {
            factors.emplace_back(p, count);
        }
    }
    if (num > 1) {
        factors.emplace_back(num, 1);
    }
    return factors;
}
}  // namespace math

/** @brief Check the unit, primes, repeated factors and mixed products. */
static void test() {
    using math::Factors;
    using math::prime_factorization;
    assert(prime_factorization(1).empty());
    assert((prime_factorization(2) == Factors{{2, 1}}));
    assert((prime_factorization(49) == Factors{{7, 2}}));
    assert((prime_factorization(360) == Factors{{2, 3}, {3, 2}, {5, 1}}));
    assert((prime_factorization(2147483647) == Factors{{2147483647, 1}}));
}

/** @brief Print each prime factor and its exponent. */
int main() {
    test();
    int num = 0;
    std::cout << "\t\tComputes the prime factorization\n\n";
    std::cout << "Type in a number: ";
    if (!(std::cin >> num) || num < 1) {
        return 1;
    }
    for (const auto &factor : math::prime_factorization(num)) {
        std::cout << factor.first << " " << factor.second << '\n';
    }
    return 0;
}
