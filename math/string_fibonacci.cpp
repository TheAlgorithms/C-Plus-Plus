/**
 * @file
 * @brief Compute Fibonacci numbers as decimal strings.
 * @details Adding digits with carry lets the result grow beyond 64 bits.
 *
 * @see fibonacci_large.cpp, fibonacci_fast.cpp, fibonacci.cpp
 */

#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace math {
/** @brief Validate a nonnegative decimal operand before addition. */
static void validate_operand(const std::string &value) {
    if (value.empty()) {
        throw std::invalid_argument("Expected a nonempty decimal string");
    }
    if (value.front() == '-') {
        throw std::invalid_argument("Negative operands are not allowed");
    }
    // Pass unsigned byte values to ::isdigit even when char is signed.
    const auto *bytes = reinterpret_cast<const unsigned char *>(value.data());
    if (!std::all_of(bytes, bytes + value.size(), ::isdigit)) {
        throw std::invalid_argument("Expected decimal digits only");
    }
}

/**
 * @brief Add nonnegative integers one decimal digit at a time.
 * @param a First decimal string.
 * @param b Second decimal string.
 * @return The sum without leading zeros.
 * @throws std::invalid_argument If either string is empty or contains a
 * non-decimal character.
 */
std::string add(const std::string &a, const std::string &b) {
    validate_operand(a);
    validate_operand(b);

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
    return digits;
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

/** @brief Check that addition rejects invalid operands. */
static void test_invalid_add(const std::string &a, const std::string &b) {
    try {
        math::add(a, b);
        assert(false && "Expected std::invalid_argument");
    } catch (const std::invalid_argument &) {
        // Expected for invalid decimal strings.
    }
}

/** @brief Check decimal addition and Fibonacci values. */
static void test() {
    test_invalid_add("", "1");
    test_invalid_add("1", "");
    test_invalid_add("-1", "2");
    test_invalid_add("2", "-1");
    test_invalid_add("1", "2.5");
    test_invalid_add("12abc", "3");
    test_invalid_add("1", "1 2");
    test_invalid_add("1", "\x80");
    assert(math::add("1", "0099") == "100");
    assert(math::add("999", "1") == "1000");
    assert(math::add("0", "000") == "0");
    assert(math::fib_Accurate(0) == "0");
    assert(math::fib_Accurate(1) == "1");
    assert(math::fib_Accurate(10) == "55");
    assert(math::fib_Accurate(100) == "354224848179261915075");
}

/** @brief Run the self-tests. */
int main() {
    test();
    return 0;
}
