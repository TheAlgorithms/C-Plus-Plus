/**
 * @file
 * @brief Implementation of the non-preemptive
 * [priority scheduling](https://en.wikipedia.org/wiki/Scheduling_(computing))
 * CPU scheduling algorithm.
 * @details
 * Non-preemptive priority scheduling assigns each process a priority value and
 * always dispatches the ready process with the highest priority when the CPU
 * becomes free. In this implementation, a **lower integer value indicates a
 * higher priority** (for example, priority `0` is scheduled before priority
 * `1`). Once a process begins execution, it runs to completion without
 * preemption.
 *
 * Tie-breaking order among ready processes:
 * 1. Lowest `priority` value first (highest priority).
 * 2. Earliest `arrival_time` first (FCFS).
 * 3. Smallest process `id` first.
 *
 * If no process is ready at the current time, the CPU stays idle and time
 * advances directly to the earliest arrival time among remaining processes.
 *
 * Example:
 * - P1(arrival=0, burst=6, prio=3), P2(1, 2, 2), P3(2, 3, 0), P4(3, 1, 1)
 * - Execution order: P1[0,6] -> P3[6,9] -> P4[9,10] -> P2[10,12]
 *
 * Per-process timing formulas:
 * - `completion_time = start_time + burst_time`
 * - `turnaround_time = completion_time - arrival_time`
 * - `waiting_time = turnaround_time - burst_time`
 * - `response_time = start_time - arrival_time`
 *
 * Time complexity: \f$O(n \log n)\f$ for sorting processes by arrival time,
 * validating unique IDs, and pushing/popping each process once from a binary
 * min-heap.
 * Space complexity: \f$O(n)\f$ for storing the sorted copy, ready queue,
 * unique-ID set, and resulting schedule.
 *
 * @author [Rohit Pandey](https://github.com/Rohit-Pandey10)
 */

#include <algorithm>  // for std::sort
#include <cassert>    // for assert
#include <cstddef>    // for std::size_t
#include <cstdint>    // for std::uint32_t, std::uint64_t
#include <iostream>   // for std::cout
#include <limits>     // for std::numeric_limits
#include <queue>      // for std::priority_queue
#include <set>        // for std::set
#include <stdexcept>  // for std::invalid_argument, std::overflow_error
#include <vector>     // for std::vector

/**
 * @namespace cpu_scheduling_algorithms::non_preemptive_priority
 * @brief Non-preemptive priority CPU scheduling algorithm.
 */
namespace cpu_scheduling_algorithms::non_preemptive_priority {

/**
 * @brief Input description of a single CPU process.
 */
struct Process {
    std::uint32_t id = 0;            ///< Unique process identifier.
    std::uint64_t arrival_time = 0;  ///< Time process first enters ready queue.
    std::uint64_t burst_time = 0;    ///< Required CPU burst time (must be > 0).
    std::uint32_t priority = 0;      ///< Lower integer means higher priority.

    /**
     * @brief Checks equality of all process fields.
     * @param other Process to compare with.
     * @returns `true` if all fields match
     * @returns `false` otherwise
     */
    bool operator==(const Process& other) const {
        return id == other.id && arrival_time == other.arrival_time &&
               burst_time == other.burst_time && priority == other.priority;
    }

    /**
     * @brief Checks inequality of process fields.
     * @param other Process to compare with.
     * @returns `true` if any field differs
     * @returns `false` otherwise
     */
    bool operator!=(const Process& other) const { return !(*this == other); }

    /**
     * @brief Strict weak ordering by (arrival_time, priority, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` precedes `other`
     * @returns `false` otherwise
     */
    bool operator<(const Process& other) const {
        if (arrival_time != other.arrival_time) {
            return arrival_time < other.arrival_time;
        }
        if (priority != other.priority) {
            return priority < other.priority;
        }
        return id < other.id;
    }

    /**
     * @brief Less-than-or-equal comparison by (arrival_time, priority, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` precedes or equals `other`
     * @returns `false` otherwise
     */
    bool operator<=(const Process& other) const { return !(other < *this); }

    /**
     * @brief Greater-than comparison by (arrival_time, priority, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` follows `other`
     * @returns `false` otherwise
     */
    bool operator>(const Process& other) const { return other < *this; }

    /**
     * @brief Greater-than-or-equal comparison by (arrival_time, priority, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` follows or equals `other`
     * @returns `false` otherwise
     */
    bool operator>=(const Process& other) const { return !(*this < other); }
};

/**
 * @brief Execution timing metrics produced for a scheduled process.
 */
struct ScheduledProcess {
    std::uint32_t id = 0;               ///< Unique process identifier.
    std::uint64_t arrival_time = 0;     ///< Time first entered ready queue.
    std::uint64_t burst_time = 0;       ///< Executed CPU burst duration.
    std::uint32_t priority = 0;         ///< Process scheduling priority.
    std::uint64_t start_time = 0;       ///< Time when CPU execution started.
    std::uint64_t completion_time = 0;  ///< Time when execution completed.
    std::uint64_t turnaround_time = 0;  ///< Completion time minus arrival time.
    std::uint64_t waiting_time = 0;     ///< Turnaround time minus burst time.
    std::uint64_t response_time = 0;    ///< Start time minus arrival time.
};

/**
 * @brief Min-heap comparator ordering ready processes by precedence.
 * @details Orders by lowest priority value first, then earliest arrival time,
 * and finally smallest process ID. Because `std::priority_queue` is a max-heap,
 * this comparator returns `true` when @p lhs has lower precedence than @p rhs.
 */
struct ReadyQueueComparator {
    /**
     * @brief Compares two ready processes for priority-queue ordering.
     * @param lhs Left-hand process.
     * @param rhs Right-hand process.
     * @returns `true` if @p lhs should be scheduled after @p rhs
     * @returns `false` otherwise
     */
    bool operator()(const Process& lhs, const Process& rhs) const {
        if (lhs.priority != rhs.priority) {
            return lhs.priority > rhs.priority;
        }
        if (lhs.arrival_time != rhs.arrival_time) {
            return lhs.arrival_time > rhs.arrival_time;
        }
        return lhs.id > rhs.id;
    }
};

/**
 * @brief Computes the non-preemptive priority execution schedule.
 * @param processes Input list of processes to schedule.
 * @returns Processes in execution order with computed timing metrics.
 * @throws std::invalid_argument If any process has `burst_time == 0` or if
 * duplicate process IDs are present.
 * @throws std::overflow_error If execution time would overflow `std::uint64_t`.
 */
std::vector<ScheduledProcess> schedule(const std::vector<Process>& processes) {
    if (processes.empty()) {
        return {};
    }

    std::set<std::uint32_t> seen_ids;
    for (const auto& proc : processes) {
        if (proc.burst_time == 0) {
            throw std::invalid_argument("burst_time must be greater than 0");
        }
        if (!seen_ids.insert(proc.id).second) {
            throw std::invalid_argument("duplicate process id");
        }
    }

    std::vector<Process> pending = processes;
    std::sort(pending.begin(), pending.end(),
              [](const Process& lhs, const Process& rhs) {
                  if (lhs.arrival_time != rhs.arrival_time) {
                      return lhs.arrival_time < rhs.arrival_time;
                  }
                  if (lhs.priority != rhs.priority) {
                      return lhs.priority < rhs.priority;
                  }
                  return lhs.id < rhs.id;
              });

    std::priority_queue<Process, std::vector<Process>, ReadyQueueComparator>
        ready_queue;
    std::vector<ScheduledProcess> result;
    result.reserve(pending.size());

    std::size_t next_index = 0;
    std::uint64_t current_time = 0;

    while (next_index < pending.size() || !ready_queue.empty()) {
        if (ready_queue.empty() &&
            current_time < pending[next_index].arrival_time) {
            current_time = pending[next_index].arrival_time;
        }

        while (next_index < pending.size() &&
               pending[next_index].arrival_time <= current_time) {
            ready_queue.push(pending[next_index]);
            ++next_index;
        }

        const Process current = ready_queue.top();
        ready_queue.pop();

        if (current_time >
            std::numeric_limits<std::uint64_t>::max() - current.burst_time) {
            throw std::overflow_error("execution time overflows uint64_t");
        }

        const std::uint64_t start_time = current_time;
        const std::uint64_t completion_time = start_time + current.burst_time;
        const std::uint64_t turnaround_time =
            completion_time - current.arrival_time;
        const std::uint64_t waiting_time = turnaround_time - current.burst_time;
        const std::uint64_t response_time = start_time - current.arrival_time;

        result.push_back(ScheduledProcess{
            current.id,
            current.arrival_time,
            current.burst_time,
            current.priority,
            start_time,
            completion_time,
            turnaround_time,
            waiting_time,
            response_time,
        });

        current_time = completion_time;
    }

    return result;
}

}  // namespace cpu_scheduling_algorithms::non_preemptive_priority

/// @cond test

/**
 * @brief Asserts all fields of a scheduled process match expected values.
 * @param actual Scheduled process produced by the scheduler.
 * @param expected Expected scheduled process metrics.
 */
static void assert_scheduled_equal(
    const cpu_scheduling_algorithms::non_preemptive_priority::ScheduledProcess&
        actual,
    const cpu_scheduling_algorithms::non_preemptive_priority::ScheduledProcess&
        expected) {
    (void)actual;
    (void)expected;
    assert(actual.id == expected.id);
    assert(actual.arrival_time == expected.arrival_time);
    assert(actual.burst_time == expected.burst_time);
    assert(actual.priority == expected.priority);
    assert(actual.start_time == expected.start_time);
    assert(actual.completion_time == expected.completion_time);
    assert(actual.turnaround_time == expected.turnaround_time);
    assert(actual.waiting_time == expected.waiting_time);
    assert(actual.response_time == expected.response_time);
}

/**
 * @brief Deterministic self-test implementations.
 */
static void test() {
    namespace npp = cpu_scheduling_algorithms::non_preemptive_priority;

    // 1. Empty input.
    {
        const auto result = npp::schedule({});
        assert(result.empty() == true);
    }

    // 2. Single process with late arrival + Process comparison operators.
    {
        const npp::Process p_low{2, 5, 4, 3};
        const npp::Process p_high{1, 5, 4, 2};
        assert((p_high == p_high) == true);
        assert((p_high != p_low) == true);
        assert((p_high < p_low) == true);
        assert((p_high <= p_low) == true);
        assert((p_low > p_high) == true);
        assert((p_low >= p_high) == true);

        const std::vector<npp::Process> input = {{1, 5, 4, 2}};
        const auto result = npp::schedule(input);
        assert(result.size() == 1);
        assert_scheduled_equal(result[0], {1, 5, 4, 2, 5, 9, 4, 0, 0});
    }

    // 3. Idle CPU gap; higher-priority process arriving after execution starts
    // must wait because scheduling is non-preemptive.
    {
        const std::vector<npp::Process> input = {
            {3, 11, 1, 0},
            {1, 0, 3, 2},
            {2, 10, 4, 5},
        };
        const auto result = npp::schedule(input);
        assert(result.size() == 3);
        assert_scheduled_equal(result[0], {1, 0, 3, 2, 0, 3, 3, 0, 0});
        assert_scheduled_equal(result[1], {2, 10, 4, 5, 10, 14, 4, 0, 0});
        assert_scheduled_equal(result[2], {3, 11, 1, 0, 14, 15, 4, 3, 3});
    }

    // 4. Higher-priority process arriving while CPU is busy runs next after the
    // currently executing process completes.
    {
        const std::vector<npp::Process> input = {
            {1, 0, 6, 3},
            {2, 1, 2, 2},
            {3, 2, 3, 0},
            {4, 3, 1, 1},
        };
        const auto result = npp::schedule(input);
        assert(result.size() == 4);
        assert_scheduled_equal(result[0], {1, 0, 6, 3, 0, 6, 6, 0, 0});
        assert_scheduled_equal(result[1], {3, 2, 3, 0, 6, 9, 7, 4, 4});
        assert_scheduled_equal(result[2], {4, 3, 1, 1, 9, 10, 7, 6, 6});
        assert_scheduled_equal(result[3], {2, 1, 2, 2, 10, 12, 11, 9, 9});
    }

    // 5. Simultaneous arrivals: priority tie-break, then arrival, then ID.
    {
        const std::vector<npp::Process> input = {
            {5, 0, 2, 1},
            {2, 0, 3, 1},
            {4, 0, 1, 0},
            {1, 0, 4, 0},
        };
        const auto result = npp::schedule(input);
        assert(result.size() == 4);
        assert_scheduled_equal(result[0], {1, 0, 4, 0, 0, 4, 4, 0, 0});
        assert_scheduled_equal(result[1], {4, 0, 1, 0, 4, 5, 5, 4, 4});
        assert_scheduled_equal(result[2], {2, 0, 3, 1, 5, 8, 8, 5, 5});
        assert_scheduled_equal(result[3], {5, 0, 2, 1, 8, 10, 10, 8, 8});
    }

    // 6. Equal priorities behave as FCFS (with ID tie-break on same arrival).
    {
        const std::vector<npp::Process> input = {
            {3, 4, 2, 1},
            {2, 2, 3, 1},
            {1, 2, 1, 1},
            {4, 0, 2, 1},
        };
        const auto result = npp::schedule(input);
        assert(result.size() == 4);
        assert_scheduled_equal(result[0], {4, 0, 2, 1, 0, 2, 2, 0, 0});
        assert_scheduled_equal(result[1], {1, 2, 1, 1, 2, 3, 1, 0, 0});
        assert_scheduled_equal(result[2], {2, 2, 3, 1, 3, 6, 4, 1, 1});
        assert_scheduled_equal(result[3], {3, 4, 2, 1, 6, 8, 4, 2, 2});
    }

    // 7. Equal priority among already-ready processes prefers earlier arrival.
    {
        const std::vector<npp::Process> input = {
            {1, 0, 5, 3},
            {2, 2, 2, 1},
            {3, 1, 2, 1},
        };
        const auto result = npp::schedule(input);
        assert(result.size() == 3);
        assert_scheduled_equal(result[0], {1, 0, 5, 3, 0, 5, 5, 0, 0});
        assert_scheduled_equal(result[1], {3, 1, 2, 1, 5, 7, 6, 4, 4});
        assert_scheduled_equal(result[2], {2, 2, 2, 1, 7, 9, 7, 5, 5});
    }

    // 8. Invalid input: zero burst time throws std::invalid_argument.
    {
        bool threw = false;
        try {
            (void)npp::schedule({{1, 0, 0, 1}});
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        assert(threw == true);
        (void)threw;
    }

    // 9. Invalid input: duplicate process IDs throw std::invalid_argument.
    {
        bool threw = false;
        try {
            (void)npp::schedule({{7, 0, 2, 1}, {7, 1, 3, 0}});
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        assert(threw == true);
        (void)threw;
    }

    // 10. Overflowing execution time throws std::overflow_error.
    {
        bool threw = false;
        const std::uint64_t near_max =
            std::numeric_limits<std::uint64_t>::max() - 2;
        try {
            (void)npp::schedule({{1, near_max, 5, 0}});
        } catch (const std::overflow_error&) {
            threw = true;
        }
        assert(threw == true);
        (void)threw;
    }

    std::cout << "All non-preemptive priority scheduling tests passed!\n";
}

/**
 * @brief Main function.
 * @returns 0 on successful exit.
 */
int main() {
    test();
    return 0;
}

/// @endcond
