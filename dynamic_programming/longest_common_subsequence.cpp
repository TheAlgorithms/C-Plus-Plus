/**
 * @file
 * @brief Longest common subsequence using dynamic programming.
 */
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/**
 * @brief Find a longest subsequence shared by two strings.
 * @param a first string
 * @param b second string
 * @return A longest common subsequence, moving left on ties.
 * @details The table stores the LCS length for each pair of prefixes.
 * Filling it takes O(mn) time and space. Backtracking takes O(m+n) time
 * and reuses the lengths without a separate table of directions.
 */
static std::string lcs(const std::string& a, const std::string& b) {
    std::size_t i = a.size();
    std::size_t j = b.size();
    std::vector<std::vector<std::size_t>> lengths(
        i + 1, std::vector<std::size_t>(j + 1));

    for (std::size_t row = 1; row <= i; ++row) {
        for (std::size_t col = 1; col <= j; ++col) {
            if (a[row - 1] == b[col - 1]) {
                lengths[row][col] = 1 + lengths[row - 1][col - 1];
            } else {
                lengths[row][col] =
                    std::max(lengths[row - 1][col], lengths[row][col - 1]);
            }
        }
    }

    std::string result(lengths[i][j], ' ');
    std::size_t pos = result.size();
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            result[--pos] = a[i - 1];
            --i;
            --j;
        } else if (lengths[i - 1][j] > lengths[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }
    return result;
}

/** @brief Check empty inputs, ties and strings beyond the old trace limit. */
static void test() {
    assert(lcs("", "abc").empty());
    assert(lcs("abc", "xyz").empty());
    assert(lcs("ab", "ba") == "b");
    assert(lcs("abcde", "ace") == "ace");
    const std::string repeated(32, 'a');
    assert(lcs(repeated, repeated) == repeated);
}

/** @brief Print the subsequence followed by its length. */
int main() {
    test();
    std::string a, b;
    std::cin >> a >> b;
    const auto sequence = lcs(a, b);
    std::cout << sequence << sequence.size();
    return 0;
}
