/**
 * @file
 * @brief Compute a [Fibonacci
 * number](https://en.wikipedia.org/wiki/Fibonacci_sequence) using
 * arbitrary-precision integers.
 *
 * Computing F(50000) (10,450 digits) took 0.800 seconds on an AMD Ryzen 5
 * 7520U (median of 12 runs with GCC 15.2, -O2, on Windows).
 *
 * \author [Krishna Vedala](https://github.com/kvedala)
 * @see fibonacci.cpp, fibonacci_fast.cpp, string_fibonacci.cpp
 */

#include <cassert>      /// for assert
#include <charconv>     /// for std::from_chars
#include <cinttypes>    /// for uint64_t
#include <ctime>        /// for std::clock, clock_t and CLOCKS_PER_SEC
#include <iostream>     /// for std::cout, std::cerr and std::scientific
#include <string_view>  /// for std::string_view

#include "./large_number.h"  /// for large_number

namespace math {
/** @brief Accept only a complete nonnegative decimal integer in range. */
static bool parse_input(std::string_view text, uint64_t &value) {
    if (text.empty()) {
        return false;
    }
    const auto *end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

/**
 * @brief Compute F(n) by keeping the last two terms of the sequence.
 * \f[f(n)=f(n-1)+f(n-2)\f]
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
        const large_number old_current = current;
        current += previous;
        previous = old_current;
    }
    return current;
}

}  // namespace math

/** @brief Check input parsing, initial terms and large Fibonacci numbers. */
static bool test() {
    using math::fib;
    uint64_t value = 0;
    assert(math::parse_input("0", value) && value == 0);
    assert(math::parse_input("12", value) && value == 12);
    assert(!math::parse_input("", value));
    assert(!math::parse_input("abc", value));
    assert(!math::parse_input("5bad", value));
    assert(!math::parse_input("-1", value));
    assert(!math::parse_input("18446744073709551616", value));
    assert(fib(0) == large_number(0));
    assert(fib(1) == large_number(1));
    assert(fib(2) == large_number(1));
    assert(fib(3) == large_number(2));
    assert(fib(100) == large_number("354224848179261915075"));

    constexpr uint64_t N = 5000;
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
            "0360311370547754724604639987588046985178408674382863125")) {
        std::cout << "Test for " << N << "^th Fibonacci number passed!" << '\n';
        return true;
    }
    std::cerr << "Fibonacci test failed at index " << N << '\n';
    return false;
}

/** @brief Print the requested Fibonacci number and computation time. */
static void print_fibonacci(uint64_t N) {
    clock_t start_time = std::clock();
    large_number result = math::fib(N);
    clock_t end_time = std::clock();
    double time_taken = static_cast<double>(end_time - start_time) /
                        static_cast<double>(CLOCKS_PER_SEC);

    std::cout << '\n'
              << N << "^th Fibonacci number: " << result << '\n'
              << "Number of digits: " << result.num_digits() << '\n'
              << "Time taken: " << std::scientific << time_taken << " s"
              << '\n';
}

/** @brief Run the tests and optionally print the requested Fibonacci number. */
int main(int argc, char *argv[]) {
    if (!test()) {
        return 1;
    }
    if (argc > 1) {
        uint64_t index = 0;
        if (argc != 2 || !math::parse_input(argv[1], index)) {
            std::cerr << "Expected one nonnegative integer.\n";
            return 1;
        }
        print_fibonacci(index);
    }

    return 0;
}
