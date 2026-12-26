/**
 * @file
 * @brief Compute powers of large numbers
 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>

namespace math {
/**
 * @brief Compute a nonnegative integer power by decimal multiplication.
 * @param base Nonnegative integer base.
 * @param exponent Nonnegative exponent.
 * @return Decimal digits of the result, with the empty product defined as 1.
 * @details Each pass multiplies the digits from right to left. The carry
 * fits in 64 bits even when the base is the largest 32-bit integer.
 */
std::string power(uint32_t base, uint32_t exponent) {
    if (base == 0 && exponent != 0) {
        return "0";
    }
    std::string digits = "1";
    for (uint32_t i = 0; i < exponent; ++i) {
        uint64_t carry = 0;
        for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
            const uint64_t product =
                static_cast<uint64_t>(*it - '0') * base + carry;
            *it = static_cast<char>('0' + product % 10);
            carry = product / 10;
        }
        if (carry != 0) {
            digits.insert(0, std::to_string(carry));
        }
    }
    return digits;
}
}  // namespace math

/** @brief Check zero, carries, and a result beyond 64 bits. */
static void test() {
    assert(math::power(0, 0) == "1");
    assert(math::power(0, 3) == "0");
    assert(math::power(7, 0) == "1");
    assert(math::power(99, 2) == "9801");
    assert(math::power(2, 100) == "1267650600228229401496703205376");
    assert(math::power(1000000000, 2) == "1000000000000000000");
}

/** @brief Read the base and exponent and print their power. */
int main() {
    test();
    int exponent = 0, base = 0;
    std::cout << "Enter base ";
    if (!(std::cin >> base) || base < 0) {
        return 1;
    }
    std::cout << "Enter exponent ";
    if (!(std::cin >> exponent) || exponent < 0) {
        return 1;
    }
    if (exponent != 0) {
        std::cout << base << "^" << exponent << " = ";
    }
    std::cout << math::power(base, exponent);
    return 0;
}
