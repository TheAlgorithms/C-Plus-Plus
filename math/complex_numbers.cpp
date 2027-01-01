/**
 * @file
 * @brief Implementation of [complex
 * numbers](https://en.wikipedia.org/wiki/Complex_number) as objects supporting
 * field operations.
 * @details
 * A complex number has the form \f$z = a + bi\f$, where \f$a\f$ is the real
 * part, \f$b\f$ is the imaginary part, and \f$i^2 = -1\f$. It can also be
 * constructed from polar coordinates \f$(r, \theta)\f$ using
 * \f$z = r(\cos\theta + i\sin\theta)\f$.
 *
 * This implementation supports rectangular and polar construction, modulus,
 * argument, complex conjugate, equality checks, stream formatting, and the
 * field operations `+`, `-`, `*`, and `/`. Division uses Smith's scaling
 * formula to avoid spurious intermediate overflow or underflow, and modulus
 * uses `std::hypot` for numerical stability.
 *
 * Time complexity: \f$O(1)\f$ for all operations.
 * Space complexity: \f$O(1)\f$.
 *
 * @author tjgurwara99
 */

#include <cassert>    /// for assert
#include <cmath>      /// for std::abs, atan2, cos, hypot, sin
#include <complex>    /// for std::abs, arg, complex, conj, polar
#include <iostream>   /// for std::cout
#include <ostream>    /// for std::ostream
#include <sstream>    /// for std::ostringstream
#include <stdexcept>  /// for std::invalid_argument

/**
 * @namespace math::complex_numbers
 * @brief Complex number representation and arithmetic operations
 */
namespace math::complex_numbers {

/**
 * @brief Class representing a complex number \f$z = a + bi\f$ over `double`.
 */
class Complex {
    double re_{0.0};  ///< The real part of the complex number
    double im_{0.0};  ///< The imaginary part of the complex number

 public:
    /**
     * @brief Constructs a complex number from rectangular or polar form.
     * @param x Real part if `is_polar` is `false`; modulus \f$r\f$ if `true`.
     * @param y Imaginary part if `is_polar` is `false`; argument \f$\theta\f$
     * (in radians) if `true`.
     * @param is_polar Selects polar initialization when `true`, rectangular
     * initialization when `false` (default).
     */
    explicit Complex(double x = 0.0, double y = 0.0, bool is_polar = false)
        : re_(is_polar ? x * std::cos(y) : x),
          im_(is_polar ? x * std::sin(y) : y) {}

    /**
     * @brief Defaulted copy constructor.
     */
    Complex(const Complex&) = default;

    /**
     * @brief Defaulted move constructor.
     */
    Complex(Complex&&) = default;

    /**
     * @brief Defaulted copy assignment operator.
     * @returns Reference to `*this`.
     */
    Complex& operator=(const Complex&) = default;

    /**
     * @brief Defaulted move assignment operator.
     * @returns Reference to `*this`.
     */
    Complex& operator=(Complex&&) = default;

    /**
     * @brief Defaulted destructor.
     */
    ~Complex() = default;

    /**
     * @brief Returns the real part of the complex number.
     * @returns Real component \f$\mathrm{Re}(z)\f$.
     */
    [[nodiscard]] double real() const { return re_; }

    /**
     * @brief Returns the imaginary part of the complex number.
     * @returns Imaginary component \f$\mathrm{Im}(z)\f$.
     */
    [[nodiscard]] double imag() const { return im_; }

    /**
     * @brief Returns the modulus (absolute value) of the complex number.
     * @returns \f$|z| = \sqrt{a^2 + b^2}\f$ computed via `std::hypot`.
     */
    [[nodiscard]] double abs() const { return std::hypot(re_, im_); }

    /**
     * @brief Returns the principal argument (phase angle) of the complex
     * number.
     * @returns Argument \f$\arg(z) \in (-\pi, \pi]\f$ in radians.
     */
    [[nodiscard]] double arg() const { return std::atan2(im_, re_); }

    /**
     * @brief Adds two complex numbers.
     * @param other Right-hand operand.
     * @returns Sum `*this + other`.
     */
    Complex operator+(const Complex& other) const {
        return Complex(re_ + other.re_, im_ + other.im_);
    }

    /**
     * @brief Subtracts another complex number from this one.
     * @param other Right-hand operand.
     * @returns Difference `*this - other`.
     */
    Complex operator-(const Complex& other) const {
        return Complex(re_ - other.re_, im_ - other.im_);
    }

    /**
     * @brief Multiplies two complex numbers.
     * @param other Right-hand operand.
     * @returns Product `*this * other`.
     */
    Complex operator*(const Complex& other) const {
        return Complex(re_ * other.re_ - im_ * other.im_,
                       re_ * other.im_ + im_ * other.re_);
    }

    /**
     * @brief Returns the complex conjugate \f$\bar{z} = a - bi\f$.
     * @note Overloads bitwise NOT (`~`) to represent conjugation, which is not
     * a bitwise operation.
     * @returns Conjugate of `*this`.
     */
    Complex operator~() const { return Complex(re_, -im_); }

    /**
     * @brief Divides this complex number by another using Smith's scaling
     * formula.
     * @param other Divisor complex number.
     * @returns Quotient `*this / other`.
     * @throws std::invalid_argument if `other` is \f$0 + 0i\f$.
     */
    Complex operator/(const Complex& other) const {
        if (other.re_ == 0.0 && other.im_ == 0.0) {
            throw std::invalid_argument("Division by zero is undefined.");
        }
        if (std::abs(other.re_) >= std::abs(other.im_)) {
            const double ratio = other.im_ / other.re_;
            const double denominator = other.re_ + other.im_ * ratio;
            return Complex((re_ + im_ * ratio) / denominator,
                           (im_ - re_ * ratio) / denominator);
        }
        const double ratio = other.re_ / other.im_;
        const double denominator = other.im_ + other.re_ * ratio;
        return Complex((re_ * ratio + im_) / denominator,
                       (im_ * ratio - re_) / denominator);
    }
};

/**
 * @brief Compares two complex numbers for exact equality.
 * @param a Left-hand operand.
 * @param b Right-hand operand.
 * @returns `true` if both real and imaginary parts are equal; `false`
 * otherwise.
 */
bool operator==(const Complex& a, const Complex& b) {
    return a.real() == b.real() && a.imag() == b.imag();
}

/**
 * @brief Compares two complex numbers for inequality.
 * @param a Left-hand operand.
 * @param b Right-hand operand.
 * @returns `true` if either the real or imaginary parts differ; `false`
 * otherwise.
 */
bool operator!=(const Complex& a, const Complex& b) { return !(a == b); }

/**
 * @brief Formats a complex number in standard form `(a + bi)` or `(a - bi)`.
 * @param os Output stream.
 * @param num Complex number to format.
 * @returns Reference to `os`.
 */
std::ostream& operator<<(std::ostream& os, const Complex& num) {
    const double real_part = (num.real() == 0.0) ? 0.0 : num.real();
    const double imag_part = (num.imag() == 0.0) ? 0.0 : num.imag();
    os << '(' << real_part;
    if (imag_part < 0.0) {
        os << " - " << -imag_part;
    } else {
        os << " + " << imag_part;
    }
    os << "i)";
    return os;
}

}  // namespace math::complex_numbers

/// @cond test

/**
 * @brief Checks whether two floating-point values are equal within a
 * tolerance.
 * @param a First value.
 * @param b Second value.
 * @param eps Maximum absolute difference allowed.
 * @returns `true` if `|a - b| <= eps`, `false` otherwise.
 */
static bool approx_equal(double a, double b, double eps = 1e-9) {
    return std::abs(a - b) <= eps;
}

/**
 * @brief Checks whether a `Complex` value matches a `std::complex<double>`
 * within a tolerance.
 * @param actual Value computed by `math::complex_numbers::Complex`.
 * @param expected Reference value computed by `std::complex<double>`.
 * @param eps Maximum absolute difference allowed per component.
 * @returns `true` if both real and imaginary parts match within `eps`, `false`
 * otherwise.
 */
static bool approx_equal(const math::complex_numbers::Complex& actual,
                         const std::complex<double>& expected,
                         double eps = 1e-9) {
    return approx_equal(actual.real(), expected.real(), eps) &&
           approx_equal(actual.imag(), expected.imag(), eps);
}

/**
 * @brief Self-test implementations using deterministic values.
 * @returns void
 */
static void test() {
    using math::complex_numbers::Complex;

    constexpr double kPi = 3.14159265358979323846;

    // Default construction and zero checks
    const Complex zero;
    assert((zero.real() == 0.0) == true);
    assert((zero.imag() == 0.0) == true);
    assert((zero.abs() == 0.0) == true);
    assert((zero.arg() == 0.0) == true);

    // Rectangular arithmetic against std::complex<double> (const correctness)
    const Complex num1(3.0, 4.0);
    const Complex num2(1.0, -2.0);
    const std::complex<double> cnum1(3.0, 4.0);
    const std::complex<double> cnum2(1.0, -2.0);

    assert(approx_equal(num1 + num2, cnum1 + cnum2) == true);
    assert(approx_equal(num1 - num2, cnum1 - cnum2) == true);
    assert(approx_equal(num1 * num2, cnum1 * cnum2) == true);
    assert(approx_equal(num1 / num2, cnum1 / cnum2) == true);
    assert(approx_equal(num2 / num1, cnum2 / cnum1) == true);
    // Division covering |other.re_| >= |other.im_| (strictly greater & equal)
    const Complex div_re_dom(4.0, 3.0);
    const Complex div_re_dom_denom(2.0, -1.0);
    assert(approx_equal(div_re_dom / div_re_dom_denom,
                        std::complex<double>(4.0, 3.0) /
                            std::complex<double>(2.0, -1.0)) == true);
    assert(approx_equal(num1 / Complex(2.0, 2.0),
                        cnum1 / std::complex<double>(2.0, 2.0)) == true);

    // Conjugate properties
    assert(approx_equal(~num1, std::conj(cnum1)) == true);
    assert((~~num1 == num1) == true);
    const Complex norm_sq = num1 * ~num1;
    assert(approx_equal(norm_sq.real(), num1.abs() * num1.abs()) == true);
    assert(approx_equal(norm_sq.imag(), 0.0) == true);

    // Modulus and argument across all quadrants and axes
    assert(approx_equal(num1.abs(), std::abs(cnum1)) == true);
    assert(approx_equal(num1.abs(), 5.0) == true);
    assert(approx_equal(num1.arg(), std::arg(cnum1)) == true);
    assert(approx_equal(Complex(-1.0, 1.0).arg(),
                        std::arg(std::complex<double>(-1.0, 1.0))) == true);
    assert(approx_equal(Complex(-1.0, -1.0).arg(),
                        std::arg(std::complex<double>(-1.0, -1.0))) == true);
    assert(approx_equal(Complex(1.0, -1.0).arg(),
                        std::arg(std::complex<double>(1.0, -1.0))) == true);
    assert(approx_equal(Complex(0.0, 5.0).arg(), kPi / 2.0) == true);
    assert(approx_equal(Complex(-5.0, 0.0).arg(), kPi) == true);

    // Polar construction
    const Complex polar_num(2.0, kPi / 3.0, true);
    const std::complex<double> expected_polar = std::polar(2.0, kPi / 3.0);
    assert(approx_equal(polar_num, expected_polar) == true);

    // Copy construction, assignment, equality, and inequality
    const Complex copy_num(num1);
    assert((copy_num == num1) == true);
    assert((copy_num != num1) == false);
    assert((num1 == num2) == false);
    assert((num1 != num2) == true);

    Complex assigned;
    assigned = num2;
    assert((assigned == num2) == true);

    // Numerical stability for extreme magnitudes
    const Complex large(3e200, 4e200);
    assert(approx_equal(large.abs(), 5e200, 1e190) == true);
    const Complex large_quotient =
        Complex(1e200, 2e200) / Complex(1e200, 2e200);
    assert(approx_equal(large_quotient, std::complex<double>(1.0, 0.0)) ==
           true);
    const Complex tiny_quotient =
        Complex(1e-200, 2e-200) / Complex(1e-200, 2e-200);
    assert(approx_equal(tiny_quotient, std::complex<double>(1.0, 0.0)) == true);
    const Complex large_re_quotient =
        Complex(2e200, 1e200) / Complex(2e200, 1e200);
    assert(approx_equal(large_re_quotient, std::complex<double>(1.0, 0.0)) ==
           true);
    const Complex tiny_re_quotient =
        Complex(2e-200, 1e-200) / Complex(2e-200, 1e-200);
    assert(approx_equal(tiny_re_quotient, std::complex<double>(1.0, 0.0)) ==
           true);

    // Division by zero throws std::invalid_argument
    bool threw_zero = false;
    try {
        const Complex unused = num1 / Complex(0.0, 0.0);
        (void)unused;
    } catch (const std::invalid_argument&) {
        threw_zero = true;
    }
    assert(threw_zero == true);

    bool threw_neg_zero = false;
    try {
        const Complex unused = num1 / Complex(0.0, -0.0);
        (void)unused;
    } catch (const std::invalid_argument&) {
        threw_neg_zero = true;
    }
    assert(threw_neg_zero == true);

    // Stream formatting (including -0.0 normalization)
    std::ostringstream oss_pos;
    oss_pos << Complex(3.0, 4.0);
    assert((oss_pos.str() == "(3 + 4i)") == true);

    std::ostringstream oss_neg;
    oss_neg << Complex(3.0, -4.0);
    assert((oss_neg.str() == "(3 - 4i)") == true);

    std::ostringstream oss_zero;
    oss_zero << Complex(-0.0, -0.0);
    assert((oss_zero.str() == "(0 + 0i)") == true);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function.
 * @returns 0 on exit.
 */
int main() {
    test();
    return 0;
}

/// @endcond
