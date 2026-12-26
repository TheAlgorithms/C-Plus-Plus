/**
 * @file
 * @brief List primes with a [linear
 * sieve](https://cp-algorithms.com/algebra/prime-sieve-linear.html).
 * @see primes_up_to_billion.cpp sieve_of_eratosthenes.cpp
 */
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

namespace math {
/**
 * @brief Generate primes with a linear sieve.
 * @details Stop at the first prime dividing i so each composite is marked
 * exactly once, by its smallest prime factor. Time and space are O(max).
 * @param max Inclusive upper bound, representable as an int.
 * @return All primes up to max in increasing order.
 */
std::vector<int> primes(std::size_t max) {
    std::vector<int> res;
    std::vector<bool> is_not_prime(max + 1, false);
    for (std::size_t i = 2; i <= max; i++) {
        if (!is_not_prime[i]) {
            res.push_back(static_cast<int>(i));
        }
        for (int p : res) {
            if (i > max / p) {
                break;
            }
            is_not_prime[i * p] = true;
            if (i % p == 0) {
                break;
            }
        }
    }
    return res;
}
}  // namespace math

/** @brief Check inclusive bounds, prime squares and composite numbers. */
static void test() {
    assert(math::primes(0).empty());
    assert(math::primes(1).empty());
    assert(math::primes(2) == std::vector<int>{2});
    const std::vector<int> expected = {2, 3, 5, 7, 11, 13, 17, 19, 23};
    assert(math::primes(23) == expected);
    assert(math::primes(25) == expected);
}

/** @brief Print the primes up to a nonnegative input. */
int main() {
    test();
    std::cout << "Calculate primes up to:\n>> ";
    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 1;
    }
    std::vector<int> ans = math::primes(n);
    for (int p : ans) {
        std::cout << p << ' ';
    }
    std::cout << '\n';
}
