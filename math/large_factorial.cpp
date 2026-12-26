/**
 * @file
 * @brief Compute [factorials](https://en.wikipedia.org/wiki/Factorial) with
 * arbitrary-precision integers.
 *
 * \author [Krishna Vedala](https://github.com/kvedala)
 * @see factorial.cpp
 */
#include <cassert>
#include <charconv>
#include <ctime>
#include <iostream>
#include <string>
#include <string_view>

#include "./large_number.h"

namespace math {
/** @brief Accept only a complete nonnegative decimal integer in range. */
static bool parse_input(std::string_view text, unsigned int &value) {
    if (text.empty()) {
        return false;
    }
    const auto *end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

/**
 * @brief Multiply consecutive factors using decimal digits.
 * @param n Nonnegative factorial argument.
 * @return The product from 1 through n, with 0! defined as 1.
 */
large_number factorial(unsigned int n) {
    large_number result(1);
    for (unsigned int i = 1; i < n; ++i) {
        result *= i + 1;
    }
    return result;
}

}  // namespace math

/** @brief Check both base cases and a result with 158 decimal digits. */
static void test() {
    using math::factorial;
    unsigned int value = 0;
    assert(math::parse_input("0", value) && value == 0);
    assert(math::parse_input("12", value) && value == 12);
    assert(!math::parse_input("", value));
    assert(!math::parse_input("abc", value));
    assert(!math::parse_input("5bad", value));
    assert(!math::parse_input("-1", value));
    assert(!math::parse_input("18446744073709551616", value));
    assert(factorial(0) == large_number(1));
    assert(factorial(1) == large_number(1));
    assert(factorial(10) == large_number(3628800));
    const large_number expected(
        "9332621544394415268169923885626670049071596826438162146859296389521759"
        "9993229915608941463976156518286253697920827223758251185210916864000000"
        "000000000000000000");
    assert(factorial(100) == expected);
}

/** @brief Compute and time a factorial supplied on the command line or stdin.
 */
int main(int argc, char *argv[]) {
    test();
    std::string input;
    if (argc == 1) {
        std::cout << "Enter a nonnegative factorial argument: ";
        std::cin >> input;
    } else if (argc == 2) {
        input = argv[1];
    }
    unsigned int number = 0;
    if (!math::parse_input(input, number)) {
        std::cerr << "Expected one nonnegative integer.\n";
        return 1;
    }

    std::clock_t start_time = std::clock();
    large_number result = math::factorial(number);
    std::clock_t end_time = std::clock();
    double time_taken =
        static_cast<double>(end_time - start_time) / CLOCKS_PER_SEC;

    std::cout << number << "! = " << result << '\n'
              << "Number of digits: " << result.num_digits() << '\n'
              << "Time taken: " << std::scientific << time_taken << " s"
              << '\n';

    result.test();

    return 0;
}
