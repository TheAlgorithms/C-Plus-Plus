/**
 * @file bead_sort.cpp
 * @brief Implementation of bead sort algorithm.
 */

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace sorting {

/**
 * @brief Sorts a vector of non-negative integers using bead sort.
 * @param arr The input vector to sort.
 * @throws std::invalid_argument If any element is negative.
 * @note Bead sort requires non-negative integers.
 */
void bead_sort(std::vector<int> &arr) {
    if (arr.empty()) {
        return;
    }

    int max = arr[0];
    for (int value : arr) {
        if (value < 0) {
            throw std::invalid_argument("bead_sort only supports non-negative integers");
        }
        if (value > max) {
            max = value;
        }
    }

    if (max == 0) {
        return;
    }

  const std::size_t size = arr.size();
constexpr std::size_t kMaxCells = 100000000ULL;

// Check before multiplying to avoid size_t overflow on 32-bit targets
if (size == 0 || static_cast<std::size_t>(max) > kMaxCells / size) {
    throw std::length_error("bead_sort input size is too large");
}

const std::size_t need = static_cast<std::size_t>(max) * size;

    std::vector<unsigned char> beads(need, 0);

    for (std::size_t i = 0; i < size; ++i) {
        for (int j = 0; j < arr[i]; ++j) {
            beads[i * static_cast<std::size_t>(max) + static_cast<std::size_t>(j)] = 1;
        }
    }

    for (int j = 0; j < max; ++j) {
        std::size_t sum = 0;
        for (std::size_t i = 0; i < size; ++i) {
            sum += beads[i * static_cast<std::size_t>(max) + static_cast<std::size_t>(j)];
            beads[i * static_cast<std::size_t>(max) + static_cast<std::size_t>(j)] = 0;
        }
        for (std::size_t i = size - sum; i < size; ++i) {
            beads[i * static_cast<std::size_t>(max) + static_cast<std::size_t>(j)] = 1;
        }
    }

    for (std::size_t i = 0; i < size; ++i) {
        int j = 0;
        while (j < max &&
               beads[i * static_cast<std::size_t>(max) + static_cast<std::size_t>(j)]) {
            ++j;
        }
        arr[i] = j;
    }
}

}  // namespace sorting

void test() {
    std::vector<int> arr1 = {5, 3, 1, 7, 4, 1, 1, 20};
    sorting::bead_sort(arr1);
    assert((arr1 == std::vector<int>{1, 1, 1, 3, 4, 5, 7, 20}));

    std::vector<int> arr2 = {0, 0, 0};
    sorting::bead_sort(arr2);
    assert((arr2 == std::vector<int>{0, 0, 0}));

    std::vector<int> arr3;
    sorting::bead_sort(arr3);
    assert(arr3.empty());

    std::vector<int> arr4 = {-1, 2, 3};
    bool threw = false;
    try {
        sorting::bead_sort(arr4);
    } catch (const std::invalid_argument &) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test();
    return 0;
}
