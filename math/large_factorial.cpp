/**
 * @file
 * @brief Compute factorials with arbitrary-precision integers.
 *
 * \author [Krishna Vedala](https://github.com/kvedala)
 * @see factorial.cpp
 */
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <iostream>

#include "./large_number.h"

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

/** @brief Check both base cases and a result with 158 decimal digits. */
static void test() {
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
    int number = 0;

    if (argc == 2) {
        number = atoi(argv[1]);
    } else {
        std::cout << "Enter the value of n(n starts from 0 ): ";
        std::cin >> number;
    }

    if (!std::cin || number < 0) {
        return 1;
    }

    std::clock_t start_time = std::clock();
    large_number result = factorial(number);
    std::clock_t end_time = std::clock();
    double time_taken =
        static_cast<double>(end_time - start_time) / CLOCKS_PER_SEC;

    std::cout << number << "! = " << result << std::endl
              << "Number of digits: " << result.num_digits() << std::endl
              << "Time taken: " << std::scientific << time_taken << " s"
              << std::endl;

    result.test();

    return 0;
}
