/**
 * @file
 * @brief Implementations for the
 * [perimeter](https://en.wikipedia.org/wiki/Perimeter) of various shapes
 * @details The perimeter of a shape is the total length of its boundary.
 * All shapes have a formula for their perimeter.
 * These implementations support multiple return types.
 * @author [OGScorpion](https://github.com/OGScorpion)
 */
#include <cassert>      // for assert
#include <cmath>        // for pow() and abs()
#include <cstdint>      // for uint16_t datatype
#include <iostream>     // for IO operations
#include <type_traits>  // for type restriction

constexpr double pi = 3.14159265358979323846;  ///< Value of \f$\pi\f$

/**
 * @namespace math
 * @brief Mathematical algorithms
 */
namespace math {
/**
 * @brief perimeter of a [square](https://en.wikipedia.org/wiki/Square) \f$(4 *
 * l)\f$
 * @tparam T data type of the parameters
 * @param length is the length of the square
 * @returns perimeter of square
 */
template <typename T>
T square_perimeter(T length) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return 4 * length;
}

/**
 * @brief perimeter of a [rectangle](https://en.wikipedia.org/wiki/Rectangle)
 * \f$(2(l + w))\f$
 * @tparam T data type of the parameters
 * @param length is the length of the rectangle
 * @param width is the width of the rectangle
 * @returns perimeter of the rectangle
 */
template <typename T>
T rect_perimeter(T length, T width) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return 2 * (length + width);
}

/**
 * @brief perimeter of a [triangle](https://en.wikipedia.org/wiki/Triangle)
 * \f$(side1 + side2 + side3)\f$
 * @tparam T data type of the parameters
 * @param side1 is the length of the first side of a triangle
 * @param side2 is the length of the second side of a triangle
 * @param side3 is the length of the third side of a triangle
 * @returns perimeter of the triangle
 */
template <typename T>
T triangle_perimeter(T side1, T side2, T side3) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return side1 + side2 + side3;
}

/**
 * @brief perimeter of a
 * [circle](https://en.wikipedia.org/wiki/perimeter_of_a_circle) \f$(2 * pi *
 * r)\f$
 * @tparam T data type of the parameters
 * @param radius is the radius of the circle
 * @returns perimeter of the circle
 */
template <typename T>
T circle_perimeter(T radius) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return 2 * pi * radius;
}

/**
 * @brief perimeter of a
 * [parallelogram](https://en.wikipedia.org/wiki/Parallelogram) \f$(2(base +
 * side))\f$
 * @tparam T data type of the parameters
 * @param base is the length of the base of the parallelogram
 * @param side is the length of the side of the parallelogram
 * @returns perimeter of the parallelogram
 */
template <typename T>
T parallelogram_perimeter(T base, T side) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return 2 * (base + side);
}

/**
 * @brief surface perimeter of a [cube](https://en.wikipedia.org/wiki/Cube)
 * \f$(12 * l)\f$
 * @tparam T data type of the parameters
 * @param length is the length of the cube
 * @returns surface perimeter of the cube
 */
template <typename T>
T cube_surface_perimeter(T length) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return 12 * length;
}

/**
 * @brief surface perimeter of a regular
 * [n-polygon](https://www.cuemath.com/measurement/perimeter-of-polygon/) \f$(n
 * * l)\f$
 * @tparam T data type of the parameters
 * @param sides is the number of sides of the polygon
 * @param length is the length of each side of the polygon
 * @returns surface perimeter of the polygon
 */
template <typename T>
T n_polygon_surface_perimeter(T sides, T length) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return sides * length;
}

/**
 * @brief perimeter of the axial cross-section (or 2D projection) of a
 * [cylinder](https://en.wikipedia.org/wiki/Cylinder) \f$(2 * radius + 2 *
 * height)\f$
 * @tparam T data type of the parameters
 * @param radius is the radius of the cylinder
 * @param height is the height of the cylinder
 * @returns perimeter of the cylinder's axial section
 */
template <typename T>
T cylinder_surface_perimeter(T radius, T height) {
    static_assert(std::is_arithmetic_v<T>, "Type T must be arithmetic type");
    return (2 * radius) + (2 * height);
}
}  // namespace math

/// @cond TEST
/**
 * @brief Self-test implementations
 * @returns void
 */
static void test() {
    // I/O variables for testing
    uint16_t int_length = 0;      // 16 bit integer length input
    uint16_t int_width = 0;       // 16 bit integer width input
    uint16_t int_base = 0;        // 16 bit integer base input
    uint16_t int_height = 0;      // 16 bit integer height input
    uint16_t int_hypotenuse = 0;  // 16 bit integer hypotenuse input
    uint16_t int_sides = 0;       // 16 bit integer sides input
    uint16_t int_expected = 0;    // 16 bit integer expected output
    uint16_t int_perimeter = 0;   // 16 bit integer output

    float float_length = NAN;     // float length input
    float float_expected = NAN;   // float expected output
    float float_perimeter = NAN;  // float output

    double double_length = NAN;     // double length input
    double double_width = NAN;      // double width input
    double double_radius = NAN;     // double radius input
    double double_height = NAN;     // double height input
    double double_expected = NAN;   // double expected output
    double double_perimeter = NAN;  // double output

    // 1st test
    int_length = 5;
    int_expected = 20;
    int_perimeter = math::square_perimeter(int_length);

    std::cout << "perimeter OF A SQUARE (int)" << '\n';
    std::cout << "Input Length: " << int_length << '\n';
    std::cout << "Expected Output: " << int_expected << '\n';
    std::cout << "Output: " << int_perimeter << '\n';
    assert(int_perimeter == int_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 2nd test
    float_length = 2.5;
    float_expected = 10;
    float_perimeter = math::square_perimeter(float_length);

    std::cout << "perimeter OF A SQUARE (float)" << '\n';
    std::cout << "Input Length: " << float_length << '\n';
    std::cout << "Expected Output: " << float_expected << '\n';
    std::cout << "Output: " << float_perimeter << '\n';
    assert(float_perimeter == float_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 3rd test
    int_length = 4;
    int_width = 7;
    int_expected = 22;
    int_perimeter = math::rect_perimeter(int_length, int_width);

    std::cout << "perimeter OF A RECTANGLE (int)" << '\n';
    std::cout << "Input Length: " << int_length << '\n';
    std::cout << "Input Width: " << int_width << '\n';
    std::cout << "Expected Output: " << int_expected << '\n';
    std::cout << "Output: " << int_perimeter << '\n';
    assert(int_perimeter == int_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 4th test
    double_length = 2.5;
    double_width = 5.7;
    double_expected = 16.4;
    double_perimeter = math::rect_perimeter(double_length, double_width);

    std::cout << "perimeter OF A RECTANGLE (double)" << '\n';
    std::cout << "Input Length: " << double_length << '\n';
    std::cout << "Input Width: " << double_width << '\n';
    std::cout << "Expected Output: " << double_expected << '\n';
    std::cout << "Output: " << double_perimeter << '\n';
    assert(double_perimeter == double_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 5th test
    int_base = 5;
    int_height = 6;
    int_hypotenuse = 7;
    int_expected = 18;
    int_perimeter =
        math::triangle_perimeter(int_base, int_height, int_hypotenuse);

    std::cout << "perimeter OF A TRIANGLE" << '\n';
    std::cout << "Input Base: " << int_base << '\n';
    std::cout << "Input Height: " << int_height << '\n';
    std::cout << "Expected Output: " << int_expected << '\n';
    std::cout << "Output: " << int_perimeter << '\n';
    assert(int_perimeter == int_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 6th test
    double_radius = 6;
    double_expected =
        37.69911184307752;  // rounded down because the double datatype
    // truncates after 14 decimal places
    double_perimeter = math::circle_perimeter(double_radius);

    std::cout << "perimeter OF A CIRCLE" << '\n';
    std::cout << "Input Radius: " << double_radius << '\n';
    std::cout << "Expected Output: " << double_expected << '\n';
    std::cout << "Output: " << double_perimeter << '\n';
    assert(std::abs(double_perimeter - double_expected) < 1e-9);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 7th test
    int_base = 6;
    int_height = 7;
    int_expected = 26;
    int_perimeter = math::parallelogram_perimeter(int_base, int_height);

    std::cout << "perimeter OF A PARALLELOGRAM" << '\n';
    std::cout << "Input Base: " << int_base << '\n';
    std::cout << "Input Height: " << int_height << '\n';
    std::cout << "Expected Output: " << int_expected << '\n';
    std::cout << "Output: " << int_perimeter << '\n';
    assert(int_perimeter == int_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 8th test
    double_length = 5.5;
    double_expected = 66.0;
    double_perimeter = math::cube_surface_perimeter(double_length);

    std::cout << "SURFACE perimeter OF A CUBE" << '\n';
    std::cout << "Input Length: " << double_length << '\n';
    std::cout << "Expected Output: " << double_expected << '\n';
    std::cout << "Output: " << double_perimeter << '\n';
    assert(double_perimeter == double_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 9th test
    int_sides = 7;
    int_length = 10;
    int_expected = 70;
    int_perimeter = math::n_polygon_surface_perimeter(int_sides, int_length);

    std::cout << "SURFACE perimeter OF A N-POLYGON" << '\n';
    std::cout << "Input Sides: " << int_sides << '\n';
    std::cout << "Input Length: " << int_length << '\n';
    std::cout << "Expected Output: " << int_expected << '\n';
    std::cout << "Output: " << int_perimeter << '\n';
    assert(int_perimeter == int_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';

    // 10th test
    double_radius = 4.0;
    double_height = 7.0;
    double_expected = 22.0;
    double_perimeter =
        math::cylinder_surface_perimeter(double_radius, double_height);

    std::cout << "SURFACE perimeter OF A CYLINDER" << '\n';
    std::cout << "Input Radius: " << double_radius << '\n';
    std::cout << "Input Height: " << double_height << '\n';
    std::cout << "Expected Output: " << double_expected << '\n';
    std::cout << "Output: " << double_perimeter << '\n';
    assert(double_perimeter == double_expected);
    std::cout << "TEST PASSED" << '\n' << '\n';
}
/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();  // run self-test implementations
    std::cout << "All tests have successfully passed!\n";
    return 0;
}

/// @endcond
