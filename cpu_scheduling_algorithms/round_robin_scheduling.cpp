/**
 * @file
 * @brief Implementation of the [Round-Robin CPU
 * scheduling](https://en.wikipedia.org/wiki/Round-robin_scheduling) algorithm
 * @details
 * Round-Robin (RR) is a preemptive CPU scheduling algorithm designed for
 * time-sharing systems. Each process in the ready queue is assigned a fixed
 * time slice called the time quantum. When a process finishes within its
 * quantum it leaves the system; otherwise it is preempted and placed at the
 * back of the ready queue after any newly arrived processes whose arrival time
 * is less than or equal to the current clock time.
 *
 * Tie-breaking rule:
 * - Processes arriving simultaneously are ordered by ascending process ID.
 * - If the CPU becomes idle, the clock advances directly to the next arrival.
 *
 * Time complexity: \f$O(n \log n + B / q)\f$, where \f$n\f$ is the number of
 * processes, \f$B\f$ is the sum of all burst times, and \f$q\f$ is the time
 * quantum.
 * Space complexity: \f$O(n)\f$ for the sorted index list, ready queue,
 * remaining burst times, and output results.
 *
 * @author [Rohit Pandey](https://github.com/Rohit-Pandey10)
 * @see fcfs_scheduling.cpp, non_preemptive_sjf_scheduling.cpp
 */

#include <algorithm>      /// for std::min, std::sort
#include <cassert>        /// for assert
#include <cmath>          /// for std::abs
#include <cstddef>        /// for std::size_t
#include <cstdint>        /// for std::uint32_t, std::uint64_t
#include <iostream>       /// for std::cout
#include <numeric>        /// for std::iota
#include <queue>          /// for std::queue
#include <stdexcept>      /// for std::invalid_argument
#include <unordered_set>  /// for std::unordered_set
#include <vector>         /// for std::vector

/**
 * @namespace cpu_scheduling_algorithms
 * @brief CPU scheduling algorithms
 */
namespace cpu_scheduling_algorithms {

/**
 * @namespace round_robin
 * @brief Functions and types for Round-Robin CPU scheduling
 */
namespace round_robin {

/**
 * @brief Represents a process submitted to the Round-Robin scheduler.
 */
struct Process {
    std::uint32_t id = 0;       ///< Unique process identifier
    std::uint64_t arrival = 0;  ///< Time at which the process arrives
    std::uint64_t burst = 0;    ///< Total CPU burst time required (> 0)
};

/**
 * @brief Scheduling metrics computed for a single completed process.
 */
struct ProcessResult {
    std::uint32_t id = 0;          ///< Process identifier
    std::uint64_t arrival = 0;     ///< Arrival time
    std::uint64_t burst = 0;       ///< Total CPU burst time
    std::uint64_t completion = 0;  ///< Time at which execution finished
    std::uint64_t turnaround = 0;  ///< Completion time minus arrival time
    std::uint64_t waiting = 0;     ///< Turnaround time minus burst time
    std::uint64_t response = 0;    ///< First start time minus arrival time
};

/**
 * @brief Aggregate result returned by the Round-Robin scheduler.
 */
struct ScheduleResult {
    std::vector<ProcessResult> processes;  ///< Results in input order
    double avg_turnaround = 0.0;           ///< Mean turnaround time
    double avg_waiting = 0.0;              ///< Mean waiting time
    double avg_response = 0.0;             ///< Mean response time
};

/**
 * @brief Schedules processes using the preemptive Round-Robin algorithm.
 * @param processes List of processes with unique IDs and positive burst times.
 * @param time_quantum Fixed CPU time slice allocated per turn (must be > 0).
 * @returns ScheduleResult containing per-process metrics in the same order as
 * `processes` along with average turnaround, waiting, and response times.
 * @throws std::invalid_argument If `time_quantum` is 0, any process has a burst
 * time of 0, or two processes share the same ID.
 */
ScheduleResult round_robin_schedule(const std::vector<Process>& processes,
                                    std::uint64_t time_quantum) {
    if (time_quantum == 0) {
        throw std::invalid_argument("time quantum must be greater than zero");
    }

    ScheduleResult result;
    const std::size_t n = processes.size();
    if (n == 0) {
        return result;
    }

    std::unordered_set<std::uint32_t> seen_ids;
    seen_ids.reserve(n);
    for (const auto& proc : processes) {
        if (proc.burst == 0) {
            throw std::invalid_argument("process burst time must be positive");
        }
        if (!seen_ids.insert(proc.id).second) {
            throw std::invalid_argument("process IDs must be unique");
        }
    }

    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&processes](std::size_t lhs, std::size_t rhs) {
                  if (processes[lhs].arrival != processes[rhs].arrival) {
                      return processes[lhs].arrival < processes[rhs].arrival;
                  }
                  return processes[lhs].id < processes[rhs].id;
              });

    result.processes.resize(n);
    std::vector<std::uint64_t> remaining(n);
    std::vector<bool> started(n, false);
    for (std::size_t i = 0; i < n; ++i) {
        remaining[i] = processes[i].burst;
        result.processes[i].id = processes[i].id;
        result.processes[i].arrival = processes[i].arrival;
        result.processes[i].burst = processes[i].burst;
    }

    std::queue<std::size_t> ready_queue;
    std::uint64_t current_time = 0;
    std::size_t next_arrival = 0;
    std::size_t completed = 0;

    std::uint64_t total_turnaround = 0;
    std::uint64_t total_waiting = 0;
    std::uint64_t total_response = 0;

    auto enqueue_arrivals = [&]() {
        while (next_arrival < n &&
               processes[order[next_arrival]].arrival <= current_time) {
            ready_queue.push(order[next_arrival]);
            ++next_arrival;
        }
    };

    while (completed < n) {
        if (ready_queue.empty()) {
            current_time = processes[order[next_arrival]].arrival;
            enqueue_arrivals();
        }

        const std::size_t idx = ready_queue.front();
        ready_queue.pop();

        if (!started[idx]) {
            started[idx] = true;
            const std::uint64_t response =
                current_time - processes[idx].arrival;
            result.processes[idx].response = response;
            total_response += response;
        }

        const std::uint64_t slice = std::min(time_quantum, remaining[idx]);
        remaining[idx] -= slice;
        current_time += slice;

        // Newly arrived processes enter the ready queue before the preempted
        // process is re-enqueued at the tail.
        enqueue_arrivals();

        if (remaining[idx] == 0) {
            const std::uint64_t completion = current_time;
            const std::uint64_t turnaround =
                completion - processes[idx].arrival;
            const std::uint64_t waiting = turnaround - processes[idx].burst;

            result.processes[idx].completion = completion;
            result.processes[idx].turnaround = turnaround;
            result.processes[idx].waiting = waiting;

            total_turnaround += turnaround;
            total_waiting += waiting;
            ++completed;
        } else {
            ready_queue.push(idx);
        }
    }

    const auto count = static_cast<double>(n);
    result.avg_turnaround = static_cast<double>(total_turnaround) / count;
    result.avg_waiting = static_cast<double>(total_waiting) / count;
    result.avg_response = static_cast<double>(total_response) / count;
    return result;
}

}  // namespace round_robin
}  // namespace cpu_scheduling_algorithms

/// @cond test

/**
 * @brief Checks whether two floating-point values are equal within a tolerance.
 * @param a First value
 * @param b Second value
 * @param eps Absolute tolerance
 * @returns `true` if `|a - b| <= eps`, `false` otherwise
 */
static bool approx_equal(double a, double b, double eps = 1e-9) {
    return std::abs(a - b) <= eps;
}

/**
 * @brief Self-test implementations covering standard and edge cases.
 * @returns void
 */
static void test() {
    using cpu_scheduling_algorithms::round_robin::Process;
    using cpu_scheduling_algorithms::round_robin::round_robin_schedule;
    using cpu_scheduling_algorithms::round_robin::ScheduleResult;

    // 1. Empty process list
    {
        const ScheduleResult res = round_robin_schedule({}, 2);
        assert(res.processes.empty() == true);
        assert(approx_equal(res.avg_turnaround, 0.0) == true);
        assert(approx_equal(res.avg_waiting, 0.0) == true);
        assert(approx_equal(res.avg_response, 0.0) == true);
    }

    // 2. Single process arriving after time 0
    {
        const std::vector<Process> procs = {{1, 5, 10}};
        const ScheduleResult res = round_robin_schedule(procs, 4);
        assert(res.processes.size() == 1);
        assert(res.processes[0].id == 1);
        assert(res.processes[0].completion == 15);
        assert(res.processes[0].turnaround == 10);
        assert(res.processes[0].waiting == 0);
        assert(res.processes[0].response == 0);
        assert(approx_equal(res.avg_turnaround, 10.0) == true);
        assert(approx_equal(res.avg_waiting, 0.0) == true);
        assert(approx_equal(res.avg_response, 0.0) == true);
    }

    // 3. Idle CPU gap between processes (both initial and mid-schedule)
    {
        const std::vector<Process> procs = {
            {1, 2, 3},
            {2, 10, 4},
        };
        const ScheduleResult res = round_robin_schedule(procs, 2);
        assert(res.processes[0].completion == 5);
        assert(res.processes[0].turnaround == 3);
        assert(res.processes[0].waiting == 0);
        assert(res.processes[0].response == 0);

        assert(res.processes[1].completion == 14);
        assert(res.processes[1].turnaround == 4);
        assert(res.processes[1].waiting == 0);
        assert(res.processes[1].response == 0);

        assert(approx_equal(res.avg_turnaround, 3.5) == true);
        assert(approx_equal(res.avg_waiting, 0.0) == true);
        assert(approx_equal(res.avg_response, 0.0) == true);
    }

    // 4. Simultaneous arrivals tied by ascending process ID; input order kept
    {
        const std::vector<Process> procs = {
            {3, 0, 5},
            {1, 0, 3},
            {2, 0, 4},
        };
        // Execution order with q = 2:
        // [0,2] ID1(rem 1), [2,4] ID2(rem 2), [4,6] ID3(rem 3),
        // [6,7] ID1(done),  [7,9] ID2(done),  [9,11] ID3(rem 1),
        // [11,12] ID3(done)
        const ScheduleResult res = round_robin_schedule(procs, 2);
        assert(res.processes[0].id == 3);
        assert(res.processes[0].completion == 12);
        assert(res.processes[0].turnaround == 12);
        assert(res.processes[0].waiting == 7);
        assert(res.processes[0].response == 4);

        assert(res.processes[1].id == 1);
        assert(res.processes[1].completion == 7);
        assert(res.processes[1].turnaround == 7);
        assert(res.processes[1].waiting == 4);
        assert(res.processes[1].response == 0);

        assert(res.processes[2].id == 2);
        assert(res.processes[2].completion == 9);
        assert(res.processes[2].turnaround == 9);
        assert(res.processes[2].waiting == 5);
        assert(res.processes[2].response == 2);

        assert(approx_equal(res.avg_turnaround, 28.0 / 3.0) == true);
        assert(approx_equal(res.avg_waiting, 16.0 / 3.0) == true);
        assert(approx_equal(res.avg_response, 2.0) == true);
    }

    // 5. Staggered arrivals with arrival exactly at quantum boundary (t = 4)
    {
        const std::vector<Process> procs = {
            {1, 0, 5},
            {2, 1, 4},
            {3, 2, 2},
            {4, 4, 1},
        };
        const ScheduleResult res = round_robin_schedule(procs, 2);
        assert(res.processes[0].completion == 12);
        assert(res.processes[0].turnaround == 12);
        assert(res.processes[0].waiting == 7);
        assert(res.processes[0].response == 0);

        assert(res.processes[1].completion == 11);
        assert(res.processes[1].turnaround == 10);
        assert(res.processes[1].waiting == 6);
        assert(res.processes[1].response == 1);

        assert(res.processes[2].completion == 6);
        assert(res.processes[2].turnaround == 4);
        assert(res.processes[2].waiting == 2);
        assert(res.processes[2].response == 2);

        assert(res.processes[3].completion == 9);
        assert(res.processes[3].turnaround == 5);
        assert(res.processes[3].waiting == 4);
        assert(res.processes[3].response == 4);

        assert(approx_equal(res.avg_turnaround, 7.75) == true);
        assert(approx_equal(res.avg_waiting, 4.75) == true);
        assert(approx_equal(res.avg_response, 1.75) == true);
    }

    // 6. Quantum larger than every burst (matches FCFS order)
    {
        const std::vector<Process> procs = {
            {2, 1, 4},
            {1, 0, 3},
            {3, 2, 5},
        };
        const ScheduleResult res = round_robin_schedule(procs, 100);
        // Execution order: ID1 [0,3], ID2 [3,7], ID3 [7,12]
        assert(res.processes[0].id == 2);
        assert(res.processes[0].completion == 7);
        assert(res.processes[0].turnaround == 6);
        assert(res.processes[0].waiting == 2);
        assert(res.processes[0].response == 2);

        assert(res.processes[1].id == 1);
        assert(res.processes[1].completion == 3);
        assert(res.processes[1].turnaround == 3);
        assert(res.processes[1].waiting == 0);
        assert(res.processes[1].response == 0);

        assert(res.processes[2].id == 3);
        assert(res.processes[2].completion == 12);
        assert(res.processes[2].turnaround == 10);
        assert(res.processes[2].waiting == 5);
        assert(res.processes[2].response == 5);
    }

    // 7. Quantum == 1
    {
        const std::vector<Process> procs = {
            {1, 0, 3},
            {2, 0, 2},
            {3, 0, 1},
        };
        const ScheduleResult res = round_robin_schedule(procs, 1);
        assert(res.processes[0].completion == 6);
        assert(res.processes[0].turnaround == 6);
        assert(res.processes[0].waiting == 3);
        assert(res.processes[0].response == 0);

        assert(res.processes[1].completion == 5);
        assert(res.processes[1].turnaround == 5);
        assert(res.processes[1].waiting == 3);
        assert(res.processes[1].response == 1);

        assert(res.processes[2].completion == 3);
        assert(res.processes[2].turnaround == 3);
        assert(res.processes[2].waiting == 2);
        assert(res.processes[2].response == 2);

        assert(approx_equal(res.avg_turnaround, 14.0 / 3.0) == true);
        assert(approx_equal(res.avg_waiting, 8.0 / 3.0) == true);
        assert(approx_equal(res.avg_response, 1.0) == true);
    }

    // 8. Invalid inputs throw std::invalid_argument
    {
        bool threw_zero_quantum = false;
        try {
            (void)round_robin_schedule({{1, 0, 3}}, 0);
        } catch (const std::invalid_argument&) {
            threw_zero_quantum = true;
        }
        assert(threw_zero_quantum == true);

        bool threw_zero_quantum_empty = false;
        try {
            (void)round_robin_schedule({}, 0);
        } catch (const std::invalid_argument&) {
            threw_zero_quantum_empty = true;
        }
        assert(threw_zero_quantum_empty == true);

        bool threw_zero_burst = false;
        try {
            (void)round_robin_schedule({{1, 0, 0}}, 2);
        } catch (const std::invalid_argument&) {
            threw_zero_burst = true;
        }
        assert(threw_zero_burst == true);

        bool threw_duplicate_id = false;
        try {
            (void)round_robin_schedule({{1, 0, 3}, {1, 2, 4}}, 2);
        } catch (const std::invalid_argument&) {
            threw_duplicate_id = true;
        }
        assert(threw_duplicate_id == true);
    }

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    test();  // run self-test implementations
    return 0;
}

/// @endcond
