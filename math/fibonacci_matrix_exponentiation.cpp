/**
 * @file
 * @brief Computes the n-th [Fibonacci
 * number](https://en.wikipedia.org/wiki/Fibonacci_number) modulo `mod` using
 * matrix exponentiation.
 * @details
 * Uses the 2x2 Fibonacci transition matrix \f$T = \begin{pmatrix} 0 & 1 \\ 1 &
 * 1 \end{pmatrix}\f$ and binary exponentiation so that
 * \f$\begin{pmatrix} F(1) & F(2) \end{pmatrix} T^{n - 1} = \begin{pmatrix} F(n)
 * & F(n + 1) \end{pmatrix}\f$ with \f$F(0) = 0, F(1) = 1\f$.
 * Modular addition and multiplication helpers prevent 64-bit unsigned overflow
 * for large moduli up to `UINT64_MAX`.
 *
 * Time complexity: \f$O(\log n)\f$ matrix multiplications.
 * Space complexity: \f$O(1)\f$.
 *
 * @author [villayatali123](https://github.com/villayatali123)
 * @author [unknown author]()
 * @see fibonacci.cpp, fibonacci_fast.cpp, string_fibonacci.cpp,
 * fibonacci_large.cpp
 */

#include <array>      /// for std::array
#include <cassert>    /// for assert
#include <cstddef>    /// for std::size_t
#include <cstdint>    /// for uint64_t
#include <iostream>   /// for std::cout
#include <limits>     /// for std::numeric_limits
#include <stdexcept>  /// for std::invalid_argument

/**
 * @namespace math::fibonacci_matrix_exponentiation
 * @brief Functions for computing Fibonacci numbers via matrix exponentiation
 */
namespace math::fibonacci_matrix_exponentiation {

/// Type alias for a 2x2 matrix of unsigned 64-bit integers.
using Matrix = std::array<std::array<uint64_t, 2>, 2>;

/**
 * @brief Computes `(a + b) mod mod` without 64-bit unsigned overflow.
 * @param a first operand
 * @param b second operand
 * @param mod modulo value (must be greater than 0)
 * @returns `(a + b) mod mod`
 */
uint64_t add_mod(uint64_t a, uint64_t b, uint64_t mod) {
    a %= mod;
    b %= mod;
    return (a >= mod - b) ? a - (mod - b) : a + b;
}

/**
 * @brief Computes `(a * b) mod mod` without 64-bit unsigned overflow.
 * @param a first operand
 * @param b second operand
 * @param mod modulo value (must be greater than 0)
 * @returns `(a * b) mod mod`
 */
uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t mod) {
    a %= mod;
    b %= mod;
    if (a == 0 || b == 0) {
        return 0;
    }
    if (a <= std::numeric_limits<uint64_t>::max() / b) {
        return (a * b) % mod;
    }

    uint64_t result = 0;
    while (b > 0) {
        if ((b & 1ULL) != 0) {
            result = add_mod(result, a, mod);
        }
        b >>= 1ULL;
        if (b > 0) {
            a = add_mod(a, a, mod);
        }
    }
    return result;
}

/**
 * @brief Multiplies two 2x2 matrices modulo `mod`.
 * @param a first 2x2 matrix
 * @param b second 2x2 matrix
 * @param mod modulo value (must be greater than 0)
 * @returns the product matrix `(a * b) mod mod`
 */
Matrix multiply_matrix(const Matrix& a, const Matrix& b, uint64_t mod) {
    Matrix res{};
    for (std::size_t i = 0; i < 2; ++i) {
        for (std::size_t j = 0; j < 2; ++j) {
            uint64_t sum = 0;
            for (std::size_t k = 0; k < 2; ++k) {
                sum = add_mod(sum, mul_mod(a[i][k], b[k][j], mod), mod);
            }
            res[i][j] = sum;
        }
    }
    return res;
}

/**
 * @brief Computes the n-th Fibonacci number modulo `mod`.
 * @param n index of the Fibonacci number to compute (`F(0) = 0`, `F(1) = 1`)
 * @param mod modulo value (must be greater than 0)
 * @throws std::invalid_argument if `mod == 0`
 * @returns `F(n) mod mod`
 */
uint64_t fibo(uint64_t n, uint64_t mod) {
    if (mod == 0) {
        throw std::invalid_argument("Modulo must be greater than zero");
    }
    if (n == 0 || mod == 1) {
        return 0;
    }

    Matrix identity = {{{1, 0}, {0, 1}}};
    Matrix transition = {{{0, 1}, {1, 1}}};

    // Starting from [F(1), F(2)] = [1, 1], applying `transition` (n - 1)
    // times yields [F(n), F(n + 1)].
    uint64_t exponent = n - 1;
    while (exponent > 0) {
        if ((exponent & 1ULL) != 0) {
            identity = multiply_matrix(identity, transition, mod);
        }
        exponent >>= 1ULL;
        if (exponent > 0) {
            transition = multiply_matrix(transition, transition, mod);
        }
    }

    // [1, 1] * identity gives F(n) = identity[0][0] + identity[1][0].
    return add_mod(identity[0][0], identity[1][0], mod);
}

}  // namespace math::fibonacci_matrix_exponentiation

/// @cond test
/**
 * @brief Self-test implementations
 */
static void test() {
    using math::fibonacci_matrix_exponentiation::fibo;
    constexpr uint64_t kMod = 1000000007ULL;
    constexpr uint64_t kLargeMod = 1000000000000000003ULL;
    constexpr uint64_t kMaxMod = std::numeric_limits<uint64_t>::max();

    // Base cases
    assert(fibo(0, kMod) == 0);
    assert(fibo(1, kMod) == 1);
    assert(fibo(2, kMod) == 1);
    assert(fibo(3, kMod) == 2);
    assert(fibo(4, kMod) == 3);

    // Standard cases
    assert(fibo(5, kMod) == 5);
    assert(fibo(6, kMod) == 8);
    assert(fibo(10, kMod) == 55);
    assert(fibo(50, kMod) == 586268941ULL);
    assert(fibo(500, 100) == 25);
    assert(fibo(500, 10000) == 4125);

    // Trivial and small moduli
    assert(fibo(0, 1) == 0);
    assert(fibo(1, 1) == 0);
    assert(fibo(10, 1) == 0);
    assert(fibo(500, 1) == 0);
    assert(fibo(6, 2) == 0);
    assert(fibo(7, 2) == 1);

    // Large indices
    assert(fibo(1000000000000ULL, kMod) == 730695249ULL);
    assert(fibo(kMaxMod, kMod) == 683972503ULL);

    // Overflow-safe large moduli (> 2^32)
    assert(fibo(92, kMaxMod) == 7540113804746346429ULL);
    assert(fibo(93, kMaxMod) == 12200160415121876738ULL);
    assert(fibo(100, kLargeMod) == 224848179261914013ULL);
    assert(fibo(1000000, kLargeMod) == 982244764584871587ULL);
    assert(fibo(1000, kMaxMod) == 6604850919967101945ULL);

    // Invalid modulo (mod == 0)
    bool threw = false;
    try {
        (void)fibo(5, 0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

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
