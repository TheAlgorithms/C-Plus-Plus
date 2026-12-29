/**
 * @file counting_sort.cpp
 * @brief Implementation of counting sort algorithm.
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstddef>
#include <stdexcept>
#include <vector>

/**
 * @namespace sorting
 * @brief Sorting algorithms
 */
namespace sorting {

namespace {

/// Maximum allowed value range for counting sort.
constexpr std::int64_t kMaxRange = 100000000LL;

/**
 * @brief Sorts a vector of integers using counting sort.
 * @param arr Input vector to sort.
 * @return A new vector containing the sorted elements.
 * @throws std::length_error If the value range is too large.
 */
std::vector<int> counting_sort_impl(const std::vector<int> &arr) {
    if (arr.empty()) {
        return {};
    }

    const auto [min_it, max_it] =
        std::minmax_element(arr.begin(), arr.end());
    const int min = *min_it;
    const int max = *max_it;

    const std::int64_t range =
        static_cast<std::int64_t>(max) - static_cast<std::int64_t>(min) + 1;
    if (range > kMaxRange) {
        throw std::length_error("counting_sort value range is too large");
    }

    std::vector<int> sorted_arr(arr.size());
    std::vector<std::size_t> count(static_cast<std::size_t>(range), 0);

    for (int value : arr) {
        ++count[static_cast<std::size_t>(
            static_cast<std::int64_t>(value) - min)];
    }

    for (std::size_t i = 1; i < count.size(); ++i) {
        count[i] += count[i - 1];
    }

    for (std::size_t i = arr.size(); i-- > 0;) {
        const std::size_t index = static_cast<std::size_t>(
            static_cast<std::int64_t>(arr[i]) - min);
        sorted_arr[count[index] - 1] = arr[i];
        --count[index];
    }

    return sorted_arr;
}

}  // namespace

/**
 * @brief Sorts a vector of integers using counting sort.
 * @param arr Input vector to sort.
 * @return A new vector containing the sorted elements.
 * @throws std::length_error If the value range is too large.
 */
std::vector<int> counting_sort(const std::vector<int> &arr) {
    return counting_sort_impl(arr);
}

}  // namespace sorting

/// @cond test
static void test() {
    std::vector<int> arr = {47, 65, 20, 66, 25, 53, 64, 69, 72, 22,
                            74, 25, 53, 15, 42, 36, 4,  69, 86, 19};
    const std::vector<int> expected = {4,  15, 19, 20, 22, 25, 25, 36, 42, 47,
                                       53, 53, 64, 65, 66, 69, 69, 72, 74, 86};
    assert(sorting::counting_sort(arr) == expected);

    assert(sorting::counting_sort({}).empty());

    const std::vector<int> neg = {-5, -1, -9};
    assert((sorting::counting_sort(neg) == std::vector<int>{-9, -5, -1}));

    const std::vector<int> large = {INT_MAX, INT_MAX - 5, INT_MAX - 2};
    assert((sorting::counting_sort(large) ==
            std::vector<int>{INT_MAX - 5, INT_MAX - 2, INT_MAX}));

    // Full-range input must fail cleanly rather than allocate impossibly.
    bool threw = false;
    try {
        sorting::counting_sort({INT_MAX, INT_MIN});
    } catch (const std::length_error &) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test();
    return 0;
}
/// @endcond
