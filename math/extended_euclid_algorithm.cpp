/**
 * @file
 * @brief GCD using [extended Euclid's algorithm]
 * (https://en.wikipedia.org/wiki/Extended_Euclidean_algorithm)
 *
 * Finding coefficients of a and b ie x and y in  Bézout's identity
 * \f[\text{gcd}(a, b) = a \times x + b \times y \f]
 * If the GCD is one, x is a multiplicative inverse of a modulo b.
 */
#include <cassert>
#include <cstdint>
#include <iostream>

/**
 * function to update the coefficients per iteration
 * \f[r_0,\,r = r,\, r_0 - \text{quotient}\times r\f]
 *
 * @param[in,out] r signed or unsigned
 * @param[in,out] r0 signed or unsigned
 * @param[in] quotient  unsigned
 */
template <typename T, typename T2>
inline void update_step(T *r, T *r0, const T2 quotient) {
    T temp = *r;
    *r = *r0 - (quotient * temp);
    *r0 = temp;
}

/**
 * Implementation using iterative algorithm from
 * [Wikipedia](https://en.wikipedia.org/wiki/Extended_Euclidean_algorithm#Pseudocode)
 *
 * @param[in] A unsigned
 * @param[in] B unsigned
 * @param[out] GCD unsigned
 * @param[out] x signed
 * @param[out] y signed
 */
template <typename T1, typename T2>
void extendedEuclid_1(T1 A, T1 B, T1 *GCD, T2 *x, T2 *y) {
    T2 s = 0, s0 = 1;
    T2 t = 1, t0 = 0;
    // Keep the inputs in order so x always multiplies A and y multiplies B.
    T1 r = B, r0 = A;

    while (r != 0) {
        T1 quotient = r0 / r;
        update_step(&r, &r0, quotient);
        update_step(&s, &s0, static_cast<T2>(quotient));
        update_step(&t, &t0, static_cast<T2>(quotient));
    }
    *GCD = r0;
    *x = s0;
    *y = t0;
}

/**
 * Implementation using recursive algorithm
 *
 * @param[in] A unsigned
 * @param[in] B unsigned
 * @param[out] GCD unsigned
 * @param[in,out] x signed
 * @param[in,out] y signed
 */
template <typename T, typename T2>
void extendedEuclid(T A, T B, T *GCD, T2 *x, T2 *y) {
    if (B == 0) {
        *GCD = A;
        *x = 1;
        *y = 0;
    } else {
        extendedEuclid(B, A % B, GCD, x, y);
        T2 temp = *x;
        *x = *y;
        *y = temp - static_cast<T2>(A / B) * (*y);
    }
}

/** @brief Verify the GCD and Bezout identity for both implementations. */
static void test() {
    const auto check = [](uint32_t a, uint32_t b, uint32_t expected) {
        uint32_t divisor = 0;
        int64_t x = 0, y = 0;
        extendedEuclid(a, b, &divisor, &x, &y);
        assert(divisor == expected && a * x + b * y == divisor);
        extendedEuclid_1(a, b, &divisor, &x, &y);
        assert(divisor == expected && a * x + b * y == divisor);
    };
    check(3, 7, 1);
    check(7, 3, 1);
    check(18, 30, 6);
    check(0, 12, 12);
    check(12, 0, 12);
    check(9, 9, 9);
    check(1, UINT32_MAX, 1);
}

/// Main function
int main() {
    test();
    uint32_t a, b, gcd;
    int64_t x, y;
    if (!(std::cin >> a >> b)) {
        return 1;
    }
    extendedEuclid(a, b, &gcd, &x, &y);
    std::cout << gcd << " " << x << " " << y << std::endl;
    extendedEuclid_1(a, b, &gcd, &x, &y);
    std::cout << gcd << " " << x << " " << y << std::endl;
    return 0;
}
