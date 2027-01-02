/**
 * \file
 * \brief Compute the running mean, population variance and standard deviation.
 *
 * \details Both methods treat all observations so far as the population.
 * They divide the sum of squared deviations by n, so a single observation
 * has zero variance. Query the statistics after adding at least one value.
 * Each update takes constant time and uses constant extra space.
 * \author [Krishna Vedala](https://github.com/kvedala)
 */
#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>

/**
 * \namespace statistics
 * \brief Statistical algorithms
 */
namespace statistics {

/**
 * @brief Compute running statistics using the first sample as an origin.
 * @details For offsets d = x - K, store their sum Ex and sum of squares Ex2.
 * Subtracting nearly equal terms can lose precision if K is far from the mean.
 * @tparam T Numeric sample type.
 */
template <typename T>
class stats_computer1 {
 public:
    /** @brief Add one observation to the running statistics.
     * \param[in] x new data sample
     */
    void new_val(T x) {
        const auto value = static_cast<double>(x);
        if (n == 0) {
            K = value;
        }
        ++n;
        const double offset = value - K;
        Ex += offset;
        Ex2 += offset * offset;
    }

    /** @brief Mean of the observations so far. */
    [[nodiscard]] double mean() const { return K + Ex / n; }

    /** @brief Population variance computed from the shifted observations. */
    [[nodiscard]] double variance() const { return (Ex2 - Ex * (Ex / n)) / n; }

    /** @brief Population standard deviation. */
    [[nodiscard]] double std() const { return std::sqrt(this->variance()); }

    /** short-hand operator to read new sample from input stream
     * \n e.g.: `std::cin >> stats1;`
     */
    friend std::istream &operator>>(std::istream &input,
                                    stats_computer1 &stat) {
        T val;
        if (input >> val) {
            stat.new_val(val);
        }
        return input;
    }

 private:
    unsigned int n = 0;
    double Ex = 0.0;
    double Ex2 = 0.0;
    double K = 0.0;
};

/**
 * @brief Compute running statistics using Welford's algorithm.
 * @details M accumulates the sum of squared deviations from the running mean.
 * @tparam T Numeric sample type.
 */
template <typename T>
class stats_computer2 {
 public:
    /** @brief Add one observation to the running statistics.
     * \param[in] x new data sample
     */
    void new_val(T x) {
        n++;
        double delta = x - mu;
        mu += delta / n;
        double delta2 = x - mu;
        M += delta * delta2;
    }

    /** @brief Mean of the observations so far. */
    [[nodiscard]] double mean() const { return mu; }

    /** @brief Population variance of the observations so far. */
    [[nodiscard]] double variance() const { return M / n; }

    /** @brief Population standard deviation. */
    [[nodiscard]] double std() const { return std::sqrt(this->variance()); }

    /** short-hand operator to read new sample from input stream
     * \n e.g.: `std::cin >> stats1;`
     */
    friend std::istream &operator>>(std::istream &input,
                                    stats_computer2 &stat) {
        T val;
        if (input >> val) {
            stat.new_val(val);
        }
        return input;
    }

 private:
    unsigned int n = 0;
    double mu = 0, M = 0;
};

}  // namespace statistics

using statistics::stats_computer1;
using statistics::stats_computer2;

/** @brief Compare both online methods with a two-pass population calculation.
 */
static void test_function() {
    constexpr std::array<float, 7> test_data = {3, 4, 5, -1.4F, -3.6F, 1.9F, 1};
    double mean = 0.0, variance = 0.0;

    stats_computer1<float> stats01;
    stats_computer2<float> stats02;

    for (float value : test_data) {
        stats01.new_val(value);
        stats02.new_val(value);
        mean += value;
    }

    mean /= test_data.size();

    for (float value : test_data) {
        const double temp = value - mean;
        variance += temp * temp;
    }
    variance /= test_data.size();

    std::cout << "<<<<<<<< Test Function >>>>>>>>" << '\n'
              << "Expected: Mean: " << mean << "\t Variance: " << variance
              << '\n';
    std::cout << "\tMethod 1:"
              << "\tMean: " << stats01.mean()
              << "\t Variance: " << stats01.variance()
              << "\t Std: " << stats01.std() << '\n';
    std::cout << "\tMethod 2:"
              << "\tMean: " << stats02.mean()
              << "\t Variance: " << stats02.variance()
              << "\t Std: " << stats02.std() << '\n';

#ifndef NDEBUG
    constexpr double tolerance = 1e-12;
    assert(std::abs(stats01.mean() - mean) < tolerance);
    assert(std::abs(stats02.mean() - mean) < tolerance);
    assert(std::abs(stats01.variance() - variance) < tolerance);
    assert(std::abs(stats02.variance() - variance) < tolerance);
    std::cout << "(Tests passed)\n";
#endif
}

/**
 * @brief Check population statistics after each successful extraction.
 * @tparam Stats An online calculator with unsigned input samples.
 */
template <typename Stats>
static void test_running_stats() {
    Stats stats;
    std::istringstream input("3 1 end");

    input >> stats;
    assert(stats.mean() == 3.0);
    assert(stats.variance() == 0.0);
    assert(stats.std() == 0.0);

    // The second sample is below the first, so its offset must be negative.
    input >> stats;
    assert(stats.mean() == 2.0);
    assert(stats.variance() == 1.0);
    assert(stats.std() == 1.0);

    input >> stats;
    assert(input.fail());
    assert(stats.mean() == 2.0);
    assert(stats.variance() == 1.0);
}

/** Main function */
int main() {
    test_running_stats<stats_computer1<unsigned int>>();
    test_running_stats<stats_computer2<unsigned int>>();

    test_function();

    std::cout
        << "Enter data. Any non-numeric data will terminate the data input."
        << '\n';

    stats_computer1<double> stats1;
    stats_computer2<double> stats2;

    while (true) {
        double val = 0.0;
        std::cout << "Enter number: ";
        if (!(std::cin >> val)) {
            break;
        }

        stats1.new_val(val);
        stats2.new_val(val);

        std::cout << "\tMethod 1:"
                  << "\tMean: " << stats1.mean()
                  << "\t Variance: " << stats1.variance()
                  << "\t Std: " << stats1.std() << '\n';
        std::cout << "\tMethod 2:"
                  << "\tMean: " << stats2.mean()
                  << "\t Variance: " << stats2.variance()
                  << "\t Std: " << stats2.std() << '\n';
    }

    return 0;
}
