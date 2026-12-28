/**
 * @file
 * @brief Implementation of the
 * [Woodbury matrix identity](https://en.wikipedia.org/wiki/Woodbury_matrix_identity)
 * for rank-\f$k\f$ matrix inverse updates and rank-1 downdating.
 * @details
 * Given \f$A^{-1}\f$, computes the updated inverse via the Woodbury identity:
 * \f[
 * (A + U C V)^{-1} = A^{-1} - A^{-1} U (C^{-1} + V A^{-1} U)^{-1} V A^{-1}
 * \f]
 * reducing the update complexity from \f$\mathcal{O}(n^3)\f$ to
 * \f$\mathcal{O}(n^2 k + k^3)\f$.
 * @author [samissue-He](https://github.com/samissue-He)
 */

#include <algorithm>  /// for std::swap
#include <cassert>    /// for assert
#include <cmath>      /// for std::abs
#include <cstddef>    /// for std::size_t
#include <iostream>   /// for std::cout
#include <stdexcept>  /// for std::invalid_argument
#include <vector>     /// for std::vector

/**
 * @namespace numerical_methods
 * @brief Numerical methods and linear algebra algorithms
 */
namespace numerical_methods {

/**
 * @namespace woodbury
 * @brief Woodbury matrix identity and rank-1 downdate functions
 */
namespace woodbury {

using Matrix = std::vector<std::vector<double>>;

/**
 * @brief Validate that a matrix is non-empty and rectangular.
 * @param mat input matrix
 * @throws std::invalid_argument if empty or jagged
 */
void validate_rectangular(const Matrix& mat) {
    if (mat.empty() || mat[0].empty()) {
        throw std::invalid_argument("matrix must be non-empty");
    }
    const std::size_t cols = mat[0].size();
    for (const auto& row : mat) {
        if (row.size() != cols) {
            throw std::invalid_argument("matrix rows must have uniform length");
        }
    }
}

/**
 * @brief Multiply two matrices \f$A\f$ (\f$m \times p\f$) and \f$B\f$
 * (\f$p \times n\f$).
 * @param a left matrix \f$A\f$ of size \f$m \times p\f$
 * @param b right matrix \f$B\f$ of size \f$p \times n\f$
 * @return product matrix \f$A B\f$ of size \f$m \times n\f$
 * @throws std::invalid_argument if either matrix is empty/jagged or dimensions
 * do not align
 */
[[nodiscard]] Matrix multiply(const Matrix& a, const Matrix& b) {
    validate_rectangular(a);
    validate_rectangular(b);
    if (a[0].size() != b.size()) {
        throw std::invalid_argument(
            "incompatible matrix dimensions for multiplication");
    }
    const std::size_t rows = a.size();
    const std::size_t inner = b.size();
    const std::size_t cols = b[0].size();
    Matrix result(rows, std::vector<double>(cols, 0.0));
    for (std::size_t i = 0; i < rows; ++i) {
        for (std::size_t k = 0; k < inner; ++k) {
            const double a_ik = a[i][k];
            for (std::size_t j = 0; j < cols; ++j) {
                result[i][j] += a_ik * b[k][j];
            }
        }
    }
    return result;
}

/**
 * @brief Solve \f$A X = B\f$ for a square \f$k \times k\f$ matrix \f$A\f$ using
 * partial-pivoting Gaussian elimination.
 * @param a square coefficient matrix \f$A\f$ (\f$k \times k\f$)
 * @param b right-hand side matrix \f$B\f$ (\f$k \times m\f$)
 * @return solution matrix \f$X\f$ (\f$k \times m\f$)
 * @throws std::invalid_argument if \f$A\f$ or \f$B\f$ is invalid, dimensions
 * mismatch, or \f$A\f$ is singular
 */
[[nodiscard]] Matrix solve_linear_system(Matrix a, Matrix b) {
    validate_rectangular(a);
    validate_rectangular(b);
    if (a.size() != a[0].size()) {
        throw std::invalid_argument("coefficient matrix A must be square");
    }
    if (b.size() != a.size()) {
        throw std::invalid_argument(
            "right-hand side B must have the same number of rows as A");
    }

    constexpr double pivot_tol = 1e-12;
    const std::size_t n = a.size();
    const std::size_t rhs_cols = b[0].size();

    for (std::size_t col = 0; col < n; ++col) {
        std::size_t pivot_row = col;
        double max_val = std::abs(a[col][col]);
        for (std::size_t row = col + 1; row < n; ++row) {
            const double candidate = std::abs(a[row][col]);
            if (candidate > max_val) {
                max_val = candidate;
                pivot_row = row;
            }
        }
        if (max_val < pivot_tol) {
            throw std::invalid_argument("matrix is singular");
        }
        if (pivot_row != col) {
            std::swap(a[col], a[pivot_row]);
            std::swap(b[col], b[pivot_row]);
        }

        const double pivot = a[col][col];
        for (std::size_t row = col + 1; row < n; ++row) {
            const double factor = a[row][col] / pivot;
            for (std::size_t j = col; j < n; ++j) {
                a[row][j] -= factor * a[col][j];
            }
            for (std::size_t j = 0; j < rhs_cols; ++j) {
                b[row][j] -= factor * b[col][j];
            }
        }
    }

    Matrix x(n, std::vector<double>(rhs_cols, 0.0));
    for (std::size_t i = n; i-- > 0;) {
        for (std::size_t j = 0; j < rhs_cols; ++j) {
            double sum = b[i][j];
            for (std::size_t col = i + 1; col < n; ++col) {
                sum -= a[i][col] * x[col][j];
            }
            x[i][j] = sum / a[i][i];
        }
    }
    return x;
}

/**
 * @brief Compute the inverse \f$M^{-1}\f$ of a small \f$k \times k\f$ square
 * matrix \f$M\f$.
 * @param mat square matrix \f$M\f$ (\f$k \times k\f$)
 * @return inverse matrix \f$M^{-1}\f$ (\f$k \times k\f$)
 * @throws std::invalid_argument if `mat` is empty, jagged, non-square, or
 * singular
 */
[[nodiscard]] Matrix invert_small_matrix(const Matrix& mat) {
    validate_rectangular(mat);
    const std::size_t k = mat.size();
    if (mat[0].size() != k) {
        throw std::invalid_argument("matrix must be square to invert");
    }
    Matrix identity(k, std::vector<double>(k, 0.0));
    for (std::size_t i = 0; i < k; ++i) {
        identity[i][i] = 1.0;
    }
    return solve_linear_system(mat, identity);
}

/**
 * @brief Compute \f$(A + U C V)^{-1}\f$ using the Woodbury matrix identity
 * given \f$A^{-1}\f$.
 * @details
 * Evaluates
 * \f[
 * (A + U C V)^{-1} = A^{-1} - A^{-1} U (C^{-1} + V A^{-1} U)^{-1} V A^{-1}
 * \f]
 * by solving the \f$k \times k\f$ linear system
 * \f$(C^{-1} + V A^{-1} U) Y = V A^{-1}\f$ instead of inverting the
 * capacitance matrix explicitly.
 * @note The caller is responsible for ensuring that `a_inv` is the true
 * inverse \f$A^{-1}\f$ of \f$A\f$; this function does not verify `a_inv`
 * against \f$A\f$.
 * @param a_inv inverse of base matrix \f$A\f$ (\f$n \times n\f$)
 * @param u_matrix update factor \f$U\f$ (\f$n \times k\f$)
 * @param c_matrix inner weight matrix \f$C\f$ (\f$k \times k\f$)
 * @param v_matrix update factor \f$V\f$ (\f$k \times n\f$)
 * @return updated inverse matrix \f$(A + U C V)^{-1}\f$ (\f$n \times n\f$)
 * @throws std::invalid_argument on dimension mismatch or singular \f$C\f$ /
 * capacitance matrix \f$C^{-1} + V A^{-1} U\f$
 */
[[nodiscard]] Matrix woodbury_inverse(const Matrix& a_inv,
                                      const Matrix& u_matrix,
                                      const Matrix& c_matrix,
                                      const Matrix& v_matrix) {
    validate_rectangular(a_inv);
    validate_rectangular(u_matrix);
    validate_rectangular(c_matrix);
    validate_rectangular(v_matrix);

    const std::size_t n = a_inv.size();
    const std::size_t k = c_matrix.size();
    if (a_inv[0].size() != n || c_matrix[0].size() != k ||
        u_matrix.size() != n || u_matrix[0].size() != k ||
        v_matrix.size() != k || v_matrix[0].size() != n) {
        throw std::invalid_argument(
            "incompatible dimensions for Woodbury update");
    }

    const Matrix a_inv_u = multiply(a_inv, u_matrix);
    const Matrix v_a_inv = multiply(v_matrix, a_inv);
    const Matrix c_inv = invert_small_matrix(c_matrix);
    const Matrix v_a_inv_u = multiply(v_matrix, a_inv_u);

    Matrix capacitance(k, std::vector<double>(k, 0.0));
    for (std::size_t i = 0; i < k; ++i) {
        for (std::size_t j = 0; j < k; ++j) {
            capacitance[i][j] = c_inv[i][j] + v_a_inv_u[i][j];
        }
    }

    // Solve K * Y = V A^(-1) instead of inverting K for better stability.
    const Matrix correction =
        multiply(a_inv_u, solve_linear_system(capacitance, v_a_inv));
    Matrix updated_inv(n, std::vector<double>(n, 0.0));
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            updated_inv[i][j] = a_inv[i][j] - correction[i][j];
        }
    }
    return updated_inv;
}

/**
 * @brief Compute \f$(A - u v^{T})^{-1}\f$ given \f$A^{-1}\f$ as a rank-1
 * downdate (Sherman-Morrison special case with \f$C = [-1]\f$).
 * @note The caller is responsible for ensuring that `a_inv` is the true
 * inverse \f$A^{-1}\f$ of \f$A\f$; this function does not verify `a_inv`
 * against \f$A\f$.
 * @param a_inv inverse of base matrix \f$A\f$ (\f$n \times n\f$)
 * @param u_vec column vector \f$u\f$ of length \f$n\f$
 * @param v_vec row vector \f$v\f$ of length \f$n\f$
 * @return downdated inverse matrix \f$(A - u v^{T})^{-1}\f$ (\f$n \times n\f$)
 * @throws std::invalid_argument on dimension mismatch or singular update
 */
[[nodiscard]] Matrix rank_one_downdate(const Matrix& a_inv,
                                       const std::vector<double>& u_vec,
                                       const std::vector<double>& v_vec) {
    if (u_vec.size() != v_vec.size() || u_vec.empty()) {
        throw std::invalid_argument(
            "u_vec and v_vec must be non-empty of equal size");
    }
    Matrix u_mat(u_vec.size(), std::vector<double>(1, 0.0));
    for (std::size_t i = 0; i < u_vec.size(); ++i) {
        u_mat[i][0] = u_vec[i];
    }
    return woodbury_inverse(a_inv, u_mat, {{-1.0}}, {v_vec});
}

}  // namespace woodbury
}  // namespace numerical_methods

/**
 * @brief Self-test implementations
 * @returns void
 */
static void tests() {
    using numerical_methods::woodbury::Matrix;
    using numerical_methods::woodbury::invert_small_matrix;
    using numerical_methods::woodbury::multiply;
    using numerical_methods::woodbury::rank_one_downdate;
    using numerical_methods::woodbury::solve_linear_system;
    using numerical_methods::woodbury::woodbury_inverse;

    const Matrix a = {{2.0, 1.0, 0.0}, {1.0, 3.0, 1.0}, {0.0, 1.0, 2.0}};
    const Matrix a_inv = invert_small_matrix(a);
    const Matrix u = {{1.0, 0.0}, {0.0, 1.0}, {1.0, 1.0}};
    const Matrix c = {{2.0, 0.0}, {0.0, 0.5}};
    const Matrix v = {{1.0, 0.0, 1.0}, {0.0, 1.0, 0.0}};

    const Matrix updated_inv = woodbury_inverse(a_inv, u, c, v);
    const Matrix ucv = multiply(multiply(u, c), v);
    Matrix a_updated = a;
    for (std::size_t i = 0; i < 3; ++i) {
        for (std::size_t j = 0; j < 3; ++j) {
            a_updated[i][j] += ucv[i][j];
        }
    }
    const Matrix prod = multiply(a_updated, updated_inv);
    for (std::size_t i = 0; i < 3; ++i) {
        for (std::size_t j = 0; j < 3; ++j) {
            const double expected = (i == j) ? 1.0 : 0.0;
            assert(std::abs(prod[i][j] - expected) < 1e-9);
        }
    }

    const Matrix b = {{5.0, 1.0, 0.0}, {1.0, 4.0, 1.0}, {0.0, 1.0, 3.0}};
    const std::vector<double> u_vec = {1.0, 0.0, 1.0};
    const std::vector<double> v_vec = {0.5, 1.0, 0.5};
    const Matrix downdated_inv =
        rank_one_downdate(invert_small_matrix(b), u_vec, v_vec);
    Matrix b_downdated = b;
    for (std::size_t i = 0; i < 3; ++i) {
        for (std::size_t j = 0; j < 3; ++j) {
            b_downdated[i][j] -= u_vec[i] * v_vec[j];
        }
    }
    const Matrix prod_down = multiply(b_downdated, downdated_inv);
    for (std::size_t i = 0; i < 3; ++i) {
        for (std::size_t j = 0; j < 3; ++j) {
            const double expected = (i == j) ? 1.0 : 0.0;
            assert(std::abs(prod_down[i][j] - expected) < 1e-9);
        }
    }

    bool threw_singular = false;
    try {
        static_cast<void>(woodbury_inverse({{1.0, 0.0}, {0.0, 1.0}},
                                           {{1.0}, {1.0}}, {{0.0}},
                                           {{1.0, 1.0}}));
    } catch (const std::invalid_argument&) {
        threw_singular = true;
    }
    assert(threw_singular);

    // Dimension mismatch in woodbury_inverse (U has 3 rows, A^-1 is 2x2)
    bool threw_woodbury_mismatch = false;
    try {
        static_cast<void>(woodbury_inverse({{1.0, 0.0}, {0.0, 1.0}},
                                           {{1.0}, {1.0}, {1.0}}, {{1.0}},
                                           {{1.0, 1.0}}));
    } catch (const std::invalid_argument&) {
        threw_woodbury_mismatch = true;
    }
    assert(threw_woodbury_mismatch);

    // Dimension mismatch in multiply (2x2 times 3x1)
    bool threw_multiply_mismatch = false;
    try {
        static_cast<void>(
            multiply({{1.0, 0.0}, {0.0, 1.0}}, {{1.0}, {2.0}, {3.0}}));
    } catch (const std::invalid_argument&) {
        threw_multiply_mismatch = true;
    }
    assert(threw_multiply_mismatch);

    // Dimension mismatch in solve_linear_system (non-square A and mismatched B)
    bool threw_solve_non_square = false;
    try {
        static_cast<void>(solve_linear_system(
            {{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}}, {{1.0}, {2.0}}));
    } catch (const std::invalid_argument&) {
        threw_solve_non_square = true;
    }
    assert(threw_solve_non_square);

    bool threw_solve_rhs_mismatch = false;
    try {
        static_cast<void>(solve_linear_system({{1.0, 0.0}, {0.0, 1.0}},
                                              {{1.0}, {2.0}, {3.0}}));
    } catch (const std::invalid_argument&) {
        threw_solve_rhs_mismatch = true;
    }
    assert(threw_solve_rhs_mismatch);

    // Non-square matrix in invert_small_matrix (2x3)
    bool threw_invert_non_square = false;
    try {
        static_cast<void>(
            invert_small_matrix({{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}}));
    } catch (const std::invalid_argument&) {
        threw_invert_non_square = true;
    }
    assert(threw_invert_non_square);

    // Dimension mismatch in rank_one_downdate (vector length != A^-1 size)
    bool threw_downdate_mismatch = false;
    try {
        static_cast<void>(rank_one_downdate({{1.0, 0.0}, {0.0, 1.0}},
                                            {1.0, 2.0, 3.0}, {1.0, 2.0, 3.0}));
    } catch (const std::invalid_argument&) {
        threw_downdate_mismatch = true;
    }
    assert(threw_downdate_mismatch);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    tests();
    return 0;
}
