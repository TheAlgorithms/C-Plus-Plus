/**
 * @file
 * @brief Compute Fibonacci numbers as decimal strings.
 * @details Adding digits with carry lets the result grow beyond 64 bits.
 *
 * @see fibonacci_large.cpp, fibonacci_fast.cpp, fibonacci.cpp
 */

#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>

/**
 * function to add two string numbers
 * \param [in] a first number in string to add
 * \param [in] b second number in string to add
 * \returns sum as a std::string
 */
std::string add(std::string a, std::string b) {
    std::string temp = "";

    // carry flag
    int carry = 0;

    // fills up with zeros
    while (a.length() < b.length()) {
        a = "0" + a;
    }

    // fills up with zeros
    while (b.length() < a.length()) {
        b = "0" + b;
    }

    // adds the numbers a and b
    for (auto i = a.size(); i > 0;) {
        --i;
        char val = static_cast<char>(a[i] + (b[i] - '0') + carry);
        if (val > '9') {
            carry = 1;
            val -= 10;
        } else {
            carry = 0;
        }
        temp = val + temp;
    }

    // processes the carry flag
    if (carry == 1) {
        temp = "1" + temp;
    }

    // removes leading zeros.
    while (temp[0] == '0' && temp.length() > 1) {
        temp = temp.substr(1);
    }

    return temp;
}

/** Fibonacci iterator
 * \param [in] n n^th Fibonacci number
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

/** @brief Check carries, initial values and a term beyond 64 bits. */
static void test() {
    assert(add("999", "1") == "1000");
    assert(add("0", "000") == "0");
    assert(fib_Accurate(0) == "0");
    assert(fib_Accurate(1) == "1");
    assert(fib_Accurate(10) == "55");
    assert(fib_Accurate(100) == "354224848179261915075");
}

/** @brief Print the requested Fibonacci number. */
int main() {
    test();
    int n = 0;
    std::cout << "Enter whatever number N you want to find the fibonacci of\n";
    if (!(std::cin >> n) || n < 0) {
        return 1;
    }
    std::cout << n << " th Fibonacci is \n";
    std::cout << fib_Accurate(n);

    return 0;
}
