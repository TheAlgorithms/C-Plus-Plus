/**
 * @file
 * @brief Test primality up to one billion with the Sieve of Eratosthenes.
 * @see prime_numbers.cpp sieve_of_eratosthenes.cpp
 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

namespace math {
/**
 * @brief Build a primality table for the inclusive interval [0, n].
 * @param n Upper bound between 0 and one billion.
 * @return A flag for each integer, including n itself.
 * @details Multiples below p squared already have a smaller prime factor.
 * The sieve takes O(n log log n) time and O(n) space.
 */
std::vector<bool> sieve(int64_t n) {
    std::vector<bool> prime(n + 1, true);
    prime[0] = false;
    if (n >= 1) {
        prime[1] = false;
    }
    for (int64_t p = 2; p * p <= n; ++p) {
        if (prime[p]) {
            for (int64_t i = p * p; i <= n; i += p) {
                prime[i] = false;
            }
        }
    }
    return prime;
}
}  // namespace math

/** @brief Check the endpoints and the first square of an odd prime. */
static void test() {
    assert(!math::sieve(0)[0]);
    assert(!math::sieve(1)[1]);
    assert(math::sieve(2)[2]);
    const auto table = math::sieve(9);
    assert(table.size() == 10);
    assert(table[7] && !table[8] && !table[9]);
}

/** @brief Read a number and print YES if it is prime, otherwise NO. */
int main() {
    test();
    int64_t n = 0;
    if (!(std::cin >> n) || n < 0 || n > 1000000000) {
        return 1;
    }
    std::cout << (math::sieve(n)[n] ? "YES" : "NO") << '\n';
    return 0;
}
