/**
 * @file
 * @brief Computes N^th Fibonacci number given as
 * input argument. Uses custom build arbitrary integers library
 * to perform additions and other operations.
 *
 * Took 0.608246 seconds to compute 50,000^th Fibonacci
 * number that contains 10450 digits!
 *
 * \author [Krishna Vedala](https://github.com/kvedala)
 * @see fibonacci.cpp, fibonacci_fast.cpp, string_fibonacci.cpp
 */

#include <cassert>
#include <cinttypes>
#include <cstdlib>
#include <ctime>
#include <iostream>

#include "./large_number.h"

/**
 * @brief Compute F(n) by keeping the last two terms of the sequence.
 * @param n Zero-based index, with F(0) = 0 and F(1) = 1.
 * @return The exact Fibonacci number as a large_number.
 */
large_number fib(uint64_t n) {
    if (n == 0) {
        return large_number(0);
    }
    large_number previous(0);
    large_number current(1);
    for (uint64_t i = 1; i < n; ++i) {
        large_number next = current;
        next += previous;
        previous = current;
        current = next;
    }
    return current;
}

/** @brief Check initial terms and a result larger than a 64-bit integer. */
static void test() {
    assert(fib(0) == large_number(0));
    assert(fib(1) == large_number(1));
    assert(fib(2) == large_number(1));
    assert(fib(3) == large_number(2));
    assert(fib(100) == large_number("354224848179261915075"));
}

/** @brief Print a Fibonacci number and verify the 5000th term. */
int main(int argc, char *argv[]) {
    test();
    uint64_t N;
    if (argc == 2) {
        N = strtoull(argv[1], NULL, 10);
    } else {
        std::cout << "Enter N: ";
        std::cin >> N;
    }

    clock_t start_time = std::clock();
    large_number result = fib(N);
    clock_t end_time = std::clock();
    double time_taken = static_cast<double>(end_time - start_time) /
                        static_cast<double>(CLOCKS_PER_SEC);

    std::cout << std::endl
              << N << "^th Fibonacci number: " << result << std::endl
              << "Number of digits: " << result.num_digits() << std::endl
              << "Time taken: " << std::scientific << time_taken << " s"
              << std::endl;

    N = 5000;
    if (fib(N) ==
        large_number(
            "387896845438832563370191630832590531208212771464624510616059721489"
            "555013904403709701082291646221066947929345285888297381348310200895"
            "498294036143015691147893836421656394410691021450563413370655865623"
            "825465670071252592990385493381392883637834751890876297071203333705"
            "292310769300851809384980180384781399674888176555465378829164426891"
            "298038461377896902150229308247566634622492307188332480328037503913"
            "035290330450584270114763524227021093463769910400671417488329842289"
            "149127310405432875329804427367682297724498774987455569190770388063"
            "704683279481135897373999311010621930814901857081539785437919530561"
            "751076105307568878376603366735544525884488624161921055345749367589"
            "784902798823435102359984466393485325641195222185956306047536464547"
            "076033090242080638258492915645287629157575914234380914230291749108"
            "898415520985443248659407979357131684169286803954530954538869811466"
            "508206686289742063932343848846524098874239587380197699382031717420"
            "893226546887936400263079778005875912967138963421425257911687275560"
            "0360311370547754724604639987588046985178408674382863125"))
        std::cout << "Test for " << N << "^th Fibonacci number passed!"
                  << std::endl;
    else
        std::cerr << "Test for " << N << "^th Fibonacci number failed!"
                  << std::endl;

    return 0;
}
