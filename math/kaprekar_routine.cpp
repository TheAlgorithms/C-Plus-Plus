/**
 * @file
 * @brief Implementation of [Kaprekar's routine]
 * (https://en.wikipedia.org/wiki/Kaprekar%27s_routine)
 *
 * Kaprekar's routine repeatedly replaces a number by the difference
 * between the largest and smallest numbers that can be formed from its
 * digits, keeping leading zeros so the number of digits stays constant.
 * For three-digit numbers with at least two distinct digits the routine
 * reaches the fixed point 495, and for four-digit numbers it reaches
 * 6174, in at most seven steps.
 *
 * @author [Zacarias-thequimo](https://github.com/Zacarias-thequimo)
 */

#include <algorithm>  /// for std::sort
#include <cassert>    /// for assert
#include <cstdint>    /// for std::uint32_t
#include <iostream>   /// for IO operations
#include <stdexcept>  /// for std::invalid_argument
#include <string>     /// for std::string
#include <vector>     /// for std::vector

/**
 * @namespace math
 * @brief Mathematical algorithms
 */
namespace math {

/**
 * @brief Applies Kaprekar's routine until a fixed point is reached
 *
 * @param number a three- or four-digit number with at least two distinct
 * digits
 * @returns the sequence of values produced, starting with the first
 * difference and ending with the fixed point (495 or 6174)
 * @throws std::invalid_argument if the number does not have three or four
 * digits, or if all its digits are the same
 */
std::vector<std::uint32_t> kaprekar_routine(std::uint32_t number) {
    if (number < 100 || number > 9999) {
        throw std::invalid_argument(
            "number must have three or four digits");
    }
    const std::size_t digits = number < 1000 ? 3 : 4;
    std::vector<std::uint32_t> sequence;
    std::uint32_t current = number;
    while (true) {
        std::string text = std::to_string(current);
        text.insert(text.begin(), digits - text.size(), '0');
        if (std::all_of(text.begin(), text.end(),
                        [&text](char digit) { return digit == text.front(); })) {
            throw std::invalid_argument(
                "number must have at least two distinct digits");
        }
        std::string ascending = text;
        std::sort(ascending.begin(), ascending.end());
        std::string descending = ascending;
        std::reverse(descending.begin(), descending.end());
        const std::uint32_t next =
            static_cast<std::uint32_t>(std::stoul(descending)) -
            static_cast<std::uint32_t>(std::stoul(ascending));
        sequence.push_back(next);
        if (next == current) {
            break;
        }
        current = next;
    }
    return sequence;
}
}  // namespace math

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    // 3524 -> 5432 - 2345 = 3087 -> 8730 - 0378 = 8352
    //      -> 8532 - 2358 = 6174
    const std::vector<std::uint32_t> expected1 = {3087, 8352, 6174};
    assert(math::kaprekar_routine(3524) == expected1);

    // The fixed points map to themselves in a single step.
    const std::vector<std::uint32_t> expected2 = {6174};
    assert(math::kaprekar_routine(6174) == expected2);
    const std::vector<std::uint32_t> expected3 = {495};
    assert(math::kaprekar_routine(495) == expected3);

    // 100 -> 100 - 001 = 99 -> 990 - 099 = 891 -> 981 - 189 = 792
    //     -> 972 - 279 = 693 -> 963 - 369 = 594 -> 954 - 459 = 495
    const std::vector<std::uint32_t> expected4 = {99, 891, 792, 693, 594, 495};
    assert(math::kaprekar_routine(100) == expected4);

    bool threw = false;
    try {
        math::kaprekar_routine(1111);
    } catch (const std::invalid_argument &) {
        threw = true;
    }
    assert(threw);

    threw = false;
    try {
        math::kaprekar_routine(42);
    } catch (const std::invalid_argument &) {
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
