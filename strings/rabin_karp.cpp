/**
 * \file
 * \brief The [Rabin-Karp
 * Algorithm](https://en.wikipedia.org/wiki/Rabin–Karp_algorithm) for finding a
 * pattern within a piece of text with complexity O(n + m)
 */
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#ifdef _MSC_VER
#include <string>  // use this for MS Visucal C++
#else
#include <cstring>
#endif

/// Prime modulus for hash functions, small enough that a hash times the base
/// still fits in 64 bits
constexpr uint32_t PRIME = 1000000007;
/// Base of the polynomial hash, one byte, so every byte of a UTF-8 string is
/// its own symbol
constexpr uint32_t BASE = 256;

namespace string_search {
/**
 * convert a string to an intger - called as hashing function
 * \param[in] s source of string to hash
 * \param[in] n length of substring to hash
 * \returns hash integer
 */
uint64_t create_hash(const std::string& s, std::size_t n) {
    uint64_t result = 0;
    for (std::size_t i = 0; i < n; ++i) {
        result = (result * BASE + static_cast<unsigned char>(s[i])) % PRIME;
    }
    return result;
}

/**
 * re-hash a string using known existing hash
 * \param[in] s source of string to hash
 * \param[in] old_index previous index of string
 * \param[in] new_index new index of string
 * \param[in] old_hash previous hash of substring
 * \param[in] high_power BASE raised to (length of substring - 1), modulo PRIME
 * \returns new hash integer
 */
uint64_t recalculate_hash(const std::string& s, std::size_t old_index,
                          std::size_t new_index, uint64_t old_hash,
                          uint64_t high_power) {
    uint64_t new_hash =
        (old_hash -
         static_cast<unsigned char>(s[old_index]) * high_power % PRIME +
         PRIME) %
        PRIME;
    return (new_hash * BASE + static_cast<unsigned char>(s[new_index])) % PRIME;
}

/**
 * compare if two sub-strings are equal
 * \param[in] str1 string pattern to search
 * \param[in] str2 text in which to search
 * \param[in] start1,end1 start and end indices for substring in str1
 * \param[in] start2,end2 start and end indices for substring in str2
 * \returns `true` if pattern was found
 * \returns `false` if pattern was not found
 * @note can this be replaced by std::string::compare?
 */
bool check_if_equal(const std::string& str1, const std::string& str2,
                    std::size_t start1, std::size_t end1, std::size_t start2,
                    std::size_t end2) {
    if (end1 - start1 != end2 - start2) {
        return false;
    }
    while (start1 <= end1 && start2 <= end2) {
        if (str1[start1] != str2[start2]) {
            return false;
        }
        start1++;
        start2++;
    }
    return true;
}

/**
 *  Perform string pattern search using Rabin-Karp algorithm
 *  @param[in] str string to search in
 *  @param[in] pat pattern to search for
 *  @return index of first occurrence of pattern
 *  @return -1 if pattern not found
 */

int rabin_karp(const std::string& str, const std::string& pat) {
    if (pat.size() > str.size()) {
        return -1;
    }
    uint64_t high_power = 1;
    for (size_t i = 1; i < pat.size(); ++i) {
        high_power = high_power * BASE % PRIME;
    }
    uint64_t pat_hash = create_hash(pat, pat.size());
    uint64_t str_hash = create_hash(str, pat.size());
    for (size_t i = 0; i <= str.size() - pat.size(); ++i) {
        if (pat_hash == str_hash &&
            check_if_equal(str, pat, i, i + pat.size() - 1, 0,
                           pat.size() - 1)) {
            return static_cast<int>(i);
        }
        if (i < str.size() - pat.size()) {
            str_hash =
                recalculate_hash(str, i, i + pat.size(), str_hash, high_power);
        }
    }
    return -1;  // return -1 if given pattern not found
}

}  // namespace string_search

using string_search::rabin_karp;

/** Main function */
int main(void) {
    assert(rabin_karp("helloWorld", "world") == -1);
    assert(rabin_karp("helloWorld", "World") == 5);
    assert(rabin_karp("this_is_c++", "c++") == 8);
    assert(rabin_karp("happy_coding", "happy") == 0);
    assert(rabin_karp("abc", "abcd") == -1);
    assert(rabin_karp("", "a") == -1);
    // patterns of about 24 characters or more used to overflow the hash
    const std::string pattern = "the_quick_brown_fox_jumps_over_the_lazy_dog";
    assert(rabin_karp("a_" + pattern + "_b", pattern) == 2);
    assert(rabin_karp("a_" + pattern + "_b", pattern + "!") == -1);
    // bytes above 127 are negative when char is signed
    assert(rabin_karp(u8"café au lait", u8"é au") == 3);
    return 0;
}
