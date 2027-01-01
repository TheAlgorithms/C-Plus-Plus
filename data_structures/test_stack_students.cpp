/**
 * @file
 * @brief Finds the highest GPA and the students who achieved it using a
 * [stack](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)).
 * @details
 * Reads pairs of student GPAs and names from an input stream and maintains a
 * linked-list-backed `stack<std::string>` containing all students tied for the
 * highest GPA seen so far:
 * - If a strictly higher GPA is read, the stack is cleared and the new student
 *   is pushed.
 * - If a GPA matches the current highest GPA within a small floating-point
 *   tolerance, the student is pushed onto the stack.
 * - After reaching the end of the input, the stack is popped in LIFO order to
 *   produce the list of top students.
 *
 * Time complexity: \f$O(n)\f$ where \f$n\f$ is the number of student records.
 * Space complexity: \f$O(n)\f$ in the worst case when all students tie for the
 * highest GPA.
 * @see stack.hpp, test_stack.cpp
 */

#include <cassert>    /// for assert
#include <cmath>      /// for std::fabs, std::isfinite
#include <cstddef>    /// for std::size_t
#include <iomanip>    /// for std::fixed, std::setprecision, std::showpoint
#include <iostream>   /// for std::cout, std::istream, std::ostream
#include <optional>   /// for std::optional, std::nullopt
#include <sstream>    /// for std::istringstream, std::ostringstream
#include <stdexcept>  /// for std::invalid_argument, std::out_of_range
#include <string>     /// for std::stod, std::string
#include <vector>     /// for std::vector

#include "stack.hpp"  /// for stack

/**
 * @namespace data_structures
 * @brief Data structure implementations and usage examples.
 */
namespace data_structures {

/**
 * @namespace stack_students
 * @brief Utilities for finding top-GPA students using a stack.
 */
namespace stack_students {

/** @brief Tolerance used when comparing floating-point GPA values. */
constexpr double gpa_epsilon = 1e-9;

/**
 * @brief Result holding the highest GPA and matching student names.
 */
struct highest_gpa_result {
    double highest_gpa = 0.0;           ///< Highest GPA encountered.
    std::vector<std::string> students;  ///< Matching student names (LIFO).
};

/**
 * @brief Reads GPA/name pairs from an input stream and finds the highest GPA
 * along with all students who achieved it in LIFO stack order.
 * @param input Input stream with alternating GPA and name tokens.
 * @returns `highest_gpa_result` when at least one finite record is read, or
 * `std::nullopt` when the input contains no valid records.
 */
std::optional<highest_gpa_result> find_highest_gpa(std::istream& input) {
    stack<std::string> stk;
    std::string gpa_token;
    std::string name;
    double highest_gpa = 0.0;
    bool has_record = false;

    while (input >> gpa_token >> name) {
        double gpa = 0.0;
        std::size_t parsed_len = 0;
        try {
            gpa = std::stod(gpa_token, &parsed_len);
        } catch (const std::invalid_argument&) {
            continue;
        } catch (const std::out_of_range&) {
            continue;
        }
        if (parsed_len != gpa_token.size() || !std::isfinite(gpa)) {
            continue;
        }
        if (!has_record || gpa > highest_gpa + gpa_epsilon) {
            stk.clear();
            stk.push(name);
            highest_gpa = gpa;
            has_record = true;
        } else if (std::fabs(gpa - highest_gpa) <= gpa_epsilon) {
            stk.push(name);
        }
    }

    if (!has_record) {
        return std::nullopt;
    }

    highest_gpa_result result;
    result.highest_gpa = highest_gpa;
    while (!stk.isEmptyStack()) {
        result.students.push_back(stk.top());
        stk.pop();
    }
    return result;
}

/**
 * @brief Formats and writes the highest GPA report to an output stream.
 * @param output Destination output stream.
 * @param result Optional result returned by `find_highest_gpa`.
 */
void print_highest_gpa_report(std::ostream& output,
                              const std::optional<highest_gpa_result>& result) {
    if (!result.has_value()) {
        output << "No valid student records found.\n";
        return;
    }

    output << std::fixed << std::showpoint << std::setprecision(2);
    output << "Highest GPA: " << result->highest_gpa << '\n';
    output << "Students with the highest GPA are:\n";
    for (const std::string& student : result->students) {
        output << student << '\n';
    }
}

}  // namespace stack_students
}  // namespace data_structures

/// @cond test
/**
 * @brief Helper to check whether two GPAs match within `gpa_epsilon`.
 * @param lhs First GPA value.
 * @param rhs Second GPA value.
 * @returns `true` if the absolute difference is within `gpa_epsilon`, else
 * `false`.
 */
static bool gpa_equals(double lhs, double rhs) {
    return std::fabs(lhs - rhs) <= data_structures::stack_students::gpa_epsilon;
}

/**
 * @brief Self-test implementations using in-memory streams.
 * @returns void
 */
static void test() {
    using data_structures::stack_students::find_highest_gpa;
    using data_structures::stack_students::print_highest_gpa_report;

    // 1. Empty input stream
    {
        std::istringstream empty_input("");
        const auto result = find_highest_gpa(empty_input);
        assert(result.has_value() == false);

        std::ostringstream report;
        print_highest_gpa_report(report, result);
        assert(report.str() == "No valid student records found.\n");
    }

    // 2. Single student record
    {
        std::istringstream single_input("3.45 Alice\n");
        const auto result = find_highest_gpa(single_input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 3.45) == true);
        assert(result->students == std::vector<std::string>({"Alice"}));
    }

    // 3. Unique highest GPA in the middle
    {
        std::istringstream input("3.10 Bob\n3.95 Carol\n3.80 Dave\n");
        const auto result = find_highest_gpa(input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 3.95) == true);
        assert(result->students == std::vector<std::string>({"Carol"}));
    }

    // 4. Ties for highest GPA preserved in LIFO stack order
    {
        std::istringstream input(
            "3.50 Eve\n3.90 Frank\n3.70 Grace\n3.9 Heidi\n");
        const auto result = find_highest_gpa(input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 3.90) == true);
        const std::vector<std::string> expected({"Heidi", "Frank"});
        assert(result->students == expected);

        std::ostringstream report;
        print_highest_gpa_report(report, result);
        const std::string expected_report =
            "Highest GPA: 3.90\n"
            "Students with the highest GPA are:\n"
            "Heidi\n"
            "Frank\n";
        assert(report.str() == expected_report);
    }

    // 5. New highest GPA clears previously tied records
    {
        std::istringstream input("3.50 Ian\n3.50 Judy\n4.00 Karl\n");
        const auto result = find_highest_gpa(input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 4.00) == true);
        assert(result->students == std::vector<std::string>({"Karl"}));
    }

    // 6. All students tied for highest GPA
    {
        std::istringstream input("3.20 Liam\n3.20 Mia\n3.20 Noah\n");
        const auto result = find_highest_gpa(input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 3.20) == true);
        const std::vector<std::string> expected({"Noah", "Mia", "Liam"});
        assert(result->students == expected);
    }

    // 7. Incomplete trailing record ignored safely
    {
        std::istringstream input("3.60 Olivia\n3.85 Paul\n4.00\n");
        const auto result = find_highest_gpa(input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 3.85) == true);
        assert(result->students == std::vector<std::string>({"Paul"}));
    }

    // 8. All non-numeric or non-finite records return std::nullopt
    {
        std::istringstream invalid_input("invalid record\n");
        assert(find_highest_gpa(invalid_input).has_value() == false);

        std::istringstream non_finite_input("nan Alice\ninf Bob\n-inf Carol\n");
        assert(find_highest_gpa(non_finite_input).has_value() == false);
    }

    // 9. Non-finite or malformed GPA skipped while valid records are retained
    {
        std::istringstream input(
            "nan Ghost\n3.5abc Bad\n3.75 Maya\ninf Phantom\n");
        const auto result = find_highest_gpa(input);
        assert(result.has_value() == true);
        assert(gpa_equals(result->highest_gpa, 3.75) == true);
        assert(result->students == std::vector<std::string>({"Maya"}));
    }

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();
    return 0;
}
/// @endcond
