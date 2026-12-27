/**
 * @file
 * @brief Compute Fibonacci numbers as decimal strings.
 * @details Adding digits with carry lets the result grow beyond 64 bits.
 *
 * @see fibonacci_large.cpp, fibonacci_fast.cpp, fibonacci.cpp
 */

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>

namespace math {
/**
 * @brief Add nonnegative integers one decimal digit at a time.
 * @param a First decimal string.
 * @param b Second decimal string.
 * @return The sum without leading zeros.
 */
std::string add(const std::string &a, const std::string &b) {
    auto i = a.size();
    auto j = b.size();
    int carry = 0;
    std::string digits;
    // Append the least significant digits first to avoid shifting the sum.
    while (i > 0 || j > 0 || carry != 0) {
        int sum = carry;
        if (i > 0) {
            sum += a[--i] - '0';
        }
        if (j > 0) {
            sum += b[--j] - '0';
        }
        digits.push_back(static_cast<char>('0' + sum % 10));
        carry = sum / 10;
    }

    while (digits.size() > 1 && digits.back() == '0') {
        digits.pop_back();
    }
    std::reverse(digits.begin(), digits.end());
    return digits.empty() ? "0" : digits;
}

/**
 * @brief Compute a Fibonacci number by adding decimal strings.
 * @param n Zero-based index, with F(0) = 0 and F(1) = 1.
 * @return The decimal representation of F(n).
 */
std::string fib_Accurate(uint64_t n) {
    std::string tmp = "";
    std::string fibMinus1 = "1";
    std::string fibMinus2 = "0";
    for (uint64_t i = 0; i < n; i++) {
        tmp = add(fibMinus1, fibMinus2);
        fibMinus2 = fibMinus1;
        fibMinus1 = tmp;
    }
    return fibMinus2;
}
}  // namespace math

/** @brief Accept a single nonnegative index with optional whitespace. */
static bool parse_index(const std::string &line, int &n) {
    std::istringstream input(line);
    char extra;
    return (input >> n) && n >= 0 && !(input >> extra);
}

/** @brief Check index parsing, decimal addition and Fibonacci values. */
static void test() {
    [[maybe_unused]] int n = 0;
    assert(parse_index(" 12 ", n) && n == 12);
    assert(!parse_index("2.5", n));
    assert(!parse_index("12abc", n));
    assert(!parse_index("1 2", n));
    assert(!parse_index("-1", n));
    assert(math::add("1", "0099") == "100");
    assert(math::add("999", "1") == "1000");
    assert(math::add("0", "000") == "0");
    assert(math::fib_Accurate(0) == "0");
    assert(math::fib_Accurate(1) == "1");
    assert(math::fib_Accurate(10) == "55");
    assert(math::fib_Accurate(100) == "354224848179261915075");
}

/** @brief Print the requested Fibonacci number. */
int main() {
    test();
    int n = 0;
    std::string line;
    std::cout << "Enter a nonnegative Fibonacci index\n";
    if (!std::getline(std::cin, line) || !parse_index(line, n)) {
        return 1;
    }
    std::cout << "F(" << n << ") = ";
    std::cout << math::fib_Accurate(n);

    return 0;
}
