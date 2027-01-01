/**
 * @file
 * @brief Implementation of the [Preemptive Shortest Job First (Shortest
 * Remaining Time First)](https://en.wikipedia.org/wiki/Shortest_remaining_time)
 * CPU scheduling algorithm.
 * @details
 * Shortest Remaining Time First (SRTF), also known as Preemptive Shortest Job
 * First (Preemptive SJF), is a CPU scheduling policy that always executes the
 * arrived process with the smallest remaining burst time. If a new process
 * arrives with a strictly shorter burst time than the remaining time of the
 * currently running process, the CPU preempts the running process and switches
 * to the newly arrived one.
 *
 * This implementation uses an event-driven simulation backed by a min-heap
 * (`std::priority_queue`), advancing directly between arrival and completion
 * events rather than ticking one unit at a time. This keeps runtime independent
 * of burst magnitude and supports large 64-bit timestamps.
 *
 * Tie-breaking order when selecting the next process from the ready queue:
 * 1. Smallest remaining burst time.
 * 2. Earliest arrival time (prevents unnecessary preemption on ties).
 * 3. Smallest process ID.
 *
 * Example:
 * - P1(arrival=0, burst=8), P2(1, 4), P3(2, 9), P4(3, 5)
 * - Timeline: P1[0,1] -> P2[1,5] -> P4[5,10] -> P1[10,17] -> P3[17,26]
 * - Completion order: P2(5), P4(10), P1(17), P3(26)
 *
 * Time complexity: \f$O(n \log n)\f$ (at most \f$n - 1\f$ preemptions, so at
 * most \f$2n - 1\f$ heap pushes and pops).
 * Space complexity: \f$O(n)\f$.
 *
 * @author [Rohit Pandey](https://github.com/Rohit-Pandey10)
 */

#include <algorithm>      // for std::sort
#include <cassert>        // for assert
#include <cmath>          // for std::fabs
#include <cstddef>        // for std::size_t
#include <cstdint>        // for std::uint32_t, std::uint64_t
#include <iostream>       // for std::cout
#include <limits>         // for std::numeric_limits
#include <queue>          // for std::priority_queue
#include <stdexcept>      // for std::invalid_argument, std::overflow_error
#include <unordered_set>  // for std::unordered_set
#include <vector>         // for std::vector

/**
 * @namespace cpu_scheduling_algorithms::preemptive_sjf
 * @brief Preemptive Shortest Job First (SRTF) CPU scheduling implementation.
 */
namespace cpu_scheduling_algorithms::preemptive_sjf {

/**
 * @brief Input description of a single process to schedule.
 */
struct Process {
    std::uint32_t id{};       ///< Unique identifier of the process.
    std::uint64_t arrival{};  ///< Time process first enters ready queue.
    std::uint64_t burst{};    ///< Total CPU burst time (must be > 0).

    /**
     * @brief Checks equality of all process fields.
     * @param other Process to compare with.
     * @returns `true` if all fields match
     * @returns `false` otherwise
     */
    bool operator==(const Process& other) const {
        return id == other.id && arrival == other.arrival &&
               burst == other.burst;
    }

    /**
     * @brief Checks inequality of process fields.
     * @param other Process to compare with.
     * @returns `true` if any field differs
     * @returns `false` otherwise
     */
    bool operator!=(const Process& other) const { return !(*this == other); }

    /**
     * @brief Strict weak ordering by (arrival, burst, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` precedes `other`
     * @returns `false` otherwise
     */
    bool operator<(const Process& other) const {
        if (arrival != other.arrival) {
            return arrival < other.arrival;
        }
        if (burst != other.burst) {
            return burst < other.burst;
        }
        return id < other.id;
    }

    /**
     * @brief Less-than-or-equal comparison by (arrival, burst, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` precedes or equals `other`
     * @returns `false` otherwise
     */
    bool operator<=(const Process& other) const { return !(other < *this); }

    /**
     * @brief Greater-than comparison by (arrival, burst, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` follows `other`
     * @returns `false` otherwise
     */
    bool operator>(const Process& other) const { return other < *this; }

    /**
     * @brief Greater-than-or-equal comparison by (arrival, burst, id).
     * @param other Process to compare with.
     * @returns `true` if `*this` follows or equals `other`
     * @returns `false` otherwise
     */
    bool operator>=(const Process& other) const { return !(*this < other); }
};

/**
 * @brief Timing metrics computed for a completed process.
 */
struct ScheduledProcess {
    std::uint32_t id{};          ///< Unique identifier of the process.
    std::uint64_t arrival{};     ///< Time process first enters ready queue.
    std::uint64_t burst{};       ///< Total CPU burst time.
    std::uint64_t start{};       ///< Time when process first runs on CPU.
    std::uint64_t completion{};  ///< Time when the process finishes.
    std::uint64_t turnaround{};  ///< Turnaround time (completion - arrival).
    std::uint64_t waiting{};     ///< Waiting time (turnaround - burst).
    std::uint64_t response{};    ///< Response time (start - arrival).
};

/**
 * @brief Contiguous CPU execution interval assigned to a single process.
 */
struct ExecutionSlice {
    std::uint32_t id{};     ///< Identifier of the executing process.
    std::uint64_t start{};  ///< Inclusive start time of the interval.
    std::uint64_t end{};    ///< Exclusive end time of the interval.
};

/**
 * @brief Complete output of an SRTF simulation.
 */
struct ScheduleResult {
    std::vector<ScheduledProcess> processes{};  ///< Ordered by completion time.
    std::vector<ExecutionSlice> timeline{};     ///< Merged execution slices.
};

/**
 * @brief Average turnaround, waiting, and response times across processes.
 */
struct ScheduleMetrics {
    double average_turnaround{};  ///< Mean turnaround time.
    double average_waiting{};     ///< Mean waiting time.
    double average_response{};    ///< Mean response time.
};

/**
 * @brief Internal entry stored inside the ready min-heap.
 */
struct ReadyEntry {
    std::uint64_t remaining{};  ///< Remaining burst time.
    std::uint64_t arrival{};    ///< Time process first enters ready queue.
    std::uint32_t id{};         ///< Unique identifier of the process.
    std::size_t index{};        ///< Index into the sorted process list.
};

/**
 * @brief Min-heap comparator ordered by (remaining, arrival, id).
 */
struct ReadyComparator {
    /**
     * @brief Compares scheduling priority of two ready queue entries.
     * @param lhs First ready queue entry.
     * @param rhs Second ready queue entry.
     * @returns `true` if `lhs` should be placed below `rhs` in the min-heap
     * @returns `false` otherwise
     */
    bool operator()(const ReadyEntry& lhs, const ReadyEntry& rhs) const {
        if (lhs.remaining != rhs.remaining) {
            return lhs.remaining > rhs.remaining;
        }
        if (lhs.arrival != rhs.arrival) {
            return lhs.arrival > rhs.arrival;
        }
        return lhs.id > rhs.id;
    }
};

/**
 * @brief Schedules processes using Preemptive SJF (SRTF).
 * @details Validates that every process has a strictly positive burst time and
 * a unique ID, then runs an event-driven simulation advancing from one arrival
 * or completion event to the next. Consecutive slices for the same process are
 * merged in the returned timeline.
 * @param processes Processes to schedule (need not be pre-sorted).
 * @returns ScheduleResult containing completed process metrics in completion
 * order and the merged execution timeline.
 * @throws std::invalid_argument if any process has burst == 0 or if duplicate
 * process IDs are present.
 */
ScheduleResult schedule(const std::vector<Process>& processes) {
    ScheduleResult result;
    if (processes.empty()) {
        return result;
    }

    std::unordered_set<std::uint32_t> seen_ids;
    seen_ids.reserve(processes.size());
    for (const auto& proc : processes) {
        if (proc.burst == 0) {
            throw std::invalid_argument(
                "Process burst time must be greater than zero.");
        }
        if (!seen_ids.insert(proc.id).second) {
            throw std::invalid_argument("Duplicate process ID detected.");
        }
    }

    std::vector<Process> sorted = processes;
    std::sort(sorted.begin(), sorted.end(),
              [](const Process& lhs, const Process& rhs) {
                  if (lhs.arrival != rhs.arrival) {
                      return lhs.arrival < rhs.arrival;
                  }
                  if (lhs.burst != rhs.burst) {
                      return lhs.burst < rhs.burst;
                  }
                  return lhs.id < rhs.id;
              });

    std::priority_queue<ReadyEntry, std::vector<ReadyEntry>, ReadyComparator>
        ready;
    std::vector<std::uint64_t> first_start(sorted.size(), 0);
    std::vector<bool> has_started(sorted.size(), false);

    result.processes.reserve(sorted.size());
    std::size_t next_index = 0;
    std::uint64_t current_time = 0;

    while (next_index < sorted.size() || !ready.empty()) {
        if (ready.empty()) {
            current_time = sorted[next_index].arrival;
        }

        while (next_index < sorted.size() &&
               sorted[next_index].arrival <= current_time) {
            const auto& proc = sorted[next_index];
            ready.push(
                ReadyEntry{proc.burst, proc.arrival, proc.id, next_index});
            ++next_index;
        }

        ReadyEntry current = ready.top();
        ready.pop();

        if (!has_started[current.index]) {
            has_started[current.index] = true;
            first_start[current.index] = current_time;
        }

        std::uint64_t run_time = current.remaining;
        if (next_index < sorted.size()) {
            const std::uint64_t time_to_next_arrival =
                sorted[next_index].arrival - current_time;
            if (time_to_next_arrival < run_time) {
                run_time = time_to_next_arrival;
            }
        }

        const std::uint64_t slice_start = current_time;
        if (current_time >
            std::numeric_limits<std::uint64_t>::max() - run_time) {
            throw std::overflow_error("execution time overflows uint64_t");
        }
        current_time += run_time;
        current.remaining -= run_time;

        if (!result.timeline.empty() &&
            result.timeline.back().id == current.id &&
            result.timeline.back().end == slice_start) {
            result.timeline.back().end = current_time;
        } else {
            result.timeline.push_back(
                ExecutionSlice{current.id, slice_start, current_time});
        }

        if (current.remaining == 0) {
            const std::uint64_t burst = sorted[current.index].burst;
            const std::uint64_t start = first_start[current.index];
            const std::uint64_t turnaround = current_time - current.arrival;
            const std::uint64_t waiting = turnaround - burst;
            const std::uint64_t response = start - current.arrival;
            result.processes.push_back(
                ScheduledProcess{current.id, current.arrival, burst, start,
                                 current_time, turnaround, waiting, response});
        } else {
            ready.push(current);
        }
    }

    return result;
}

/**
 * @brief Computes mean turnaround, waiting, and response times.
 * @param scheduled Completed processes produced by `schedule()`.
 * @returns ScheduleMetrics with all fields set to 0.0 if `scheduled` is empty.
 */
ScheduleMetrics compute_metrics(
    const std::vector<ScheduledProcess>& scheduled) {
    if (scheduled.empty()) {
        return ScheduleMetrics{};
    }

    std::uint64_t total_turnaround = 0;
    std::uint64_t total_waiting = 0;
    std::uint64_t total_response = 0;
    constexpr std::uint64_t kMaxU64 = std::numeric_limits<std::uint64_t>::max();

    for (const auto& proc : scheduled) {
        if (total_turnaround > kMaxU64 - proc.turnaround ||
            total_waiting > kMaxU64 - proc.waiting ||
            total_response > kMaxU64 - proc.response) {
            throw std::overflow_error("metric total overflows uint64_t");
        }
        total_turnaround += proc.turnaround;
        total_waiting += proc.waiting;
        total_response += proc.response;
    }

    const auto count = static_cast<double>(scheduled.size());
    return ScheduleMetrics{
        static_cast<double>(total_turnaround) / count,
        static_cast<double>(total_waiting) / count,
        static_cast<double>(total_response) / count,
    };
}

}  // namespace cpu_scheduling_algorithms::preemptive_sjf

/// @cond test
namespace {

namespace srtf = cpu_scheduling_algorithms::preemptive_sjf;

/**
 * @brief Checks approximate equality between two floating-point values.
 * @param actual Observed value.
 * @param expected Reference value.
 * @returns `true` if `|actual - expected| < 1e-9`
 * @returns `false` otherwise
 */
bool approx_equal(double actual, double expected) {
    constexpr double kEpsilon = 1e-9;
    return std::fabs(actual - expected) < kEpsilon;
}

/**
 * @brief Self-test for empty input.
 */
void test_empty() {
    const srtf::ScheduleResult result = srtf::schedule({});
    assert(result.processes.empty() == true);
    assert(result.timeline.empty() == true);

    const srtf::ScheduleMetrics metrics =
        srtf::compute_metrics(result.processes);
    assert(approx_equal(metrics.average_turnaround, 0.0) == true);
    assert(approx_equal(metrics.average_waiting, 0.0) == true);
    assert(approx_equal(metrics.average_response, 0.0) == true);
}

/**
 * @brief Self-test for a single process arriving after t = 0.
 */
void test_single_late_arrival() {
    const srtf::ScheduleResult result = srtf::schedule({{7, 10, 4}});
    assert(result.processes.size() == 1);
    // Verify Process comparison operators.
    const srtf::Process p_early{1, 0, 5};
    const srtf::Process p_short{2, 0, 3};
    assert((p_early == p_early) == true);
    assert((p_early != p_short) == true);
    assert((p_short < p_early) == true);
    assert((p_short <= p_early) == true);
    assert((p_early > p_short) == true);
    assert((p_early >= p_short) == true);

    assert(result.processes[0].id == 7);
    assert(result.processes[0].arrival == 10);
    assert(result.processes[0].burst == 4);
    assert(result.processes[0].start == 10);
    assert(result.processes[0].completion == 14);
    assert(result.processes[0].turnaround == 4);
    assert(result.processes[0].waiting == 0);
    assert(result.processes[0].response == 0);

    assert(result.timeline.size() == 1);
    assert(result.timeline[0].id == 7);
    assert(result.timeline[0].start == 10);
    assert(result.timeline[0].end == 14);
}

/**
 * @brief Self-test for an idle CPU gap between non-overlapping processes.
 */
void test_idle_gap() {
    const srtf::ScheduleResult result = srtf::schedule({{2, 10, 4}, {1, 2, 3}});
    assert(result.processes.size() == 2);

    assert(result.processes[0].id == 1);
    assert(result.processes[0].completion == 5);
    assert(result.processes[0].turnaround == 3);
    assert(result.processes[0].waiting == 0);
    assert(result.processes[0].response == 0);

    assert(result.processes[1].id == 2);
    assert(result.processes[1].completion == 14);
    assert(result.processes[1].turnaround == 4);
    assert(result.processes[1].waiting == 0);
    assert(result.processes[1].response == 0);

    assert(result.timeline.size() == 2);
    assert(result.timeline[0].start == 2);
    assert(result.timeline[0].end == 5);
    assert(result.timeline[1].start == 10);
    assert(result.timeline[1].end == 14);
}

/**
 * @brief Self-test for classic mid-execution preemption (textbook example).
 */
void test_preemption() {
    const std::vector<srtf::Process> processes = {
        {1, 0, 8},
        {2, 1, 4},
        {3, 2, 9},
        {4, 3, 5},
    };
    const srtf::ScheduleResult result = srtf::schedule(processes);
    assert(result.processes.size() == 4);

    // Completion order: P2 (5), P4 (10), P1 (17), P3 (26).
    assert(result.processes[0].id == 2);
    assert(result.processes[0].start == 1);
    assert(result.processes[0].completion == 5);
    assert(result.processes[0].turnaround == 4);
    assert(result.processes[0].waiting == 0);
    assert(result.processes[0].response == 0);

    assert(result.processes[1].id == 4);
    assert(result.processes[1].start == 5);
    assert(result.processes[1].completion == 10);
    assert(result.processes[1].turnaround == 7);
    assert(result.processes[1].waiting == 2);
    assert(result.processes[1].response == 2);

    assert(result.processes[2].id == 1);
    assert(result.processes[2].start == 0);
    assert(result.processes[2].completion == 17);
    assert(result.processes[2].turnaround == 17);
    assert(result.processes[2].waiting == 9);
    assert(result.processes[2].response == 0);

    assert(result.processes[3].id == 3);
    assert(result.processes[3].start == 17);
    assert(result.processes[3].completion == 26);
    assert(result.processes[3].turnaround == 24);
    assert(result.processes[3].waiting == 15);
    assert(result.processes[3].response == 15);

    assert(result.timeline.size() == 5);
    assert(result.timeline[0].id == 1);
    assert(result.timeline[0].start == 0);
    assert(result.timeline[0].end == 1);
    assert(result.timeline[1].id == 2);
    assert(result.timeline[1].start == 1);
    assert(result.timeline[1].end == 5);
    assert(result.timeline[2].id == 4);
    assert(result.timeline[2].start == 5);
    assert(result.timeline[2].end == 10);
    assert(result.timeline[3].id == 1);
    assert(result.timeline[3].start == 10);
    assert(result.timeline[3].end == 17);
    assert(result.timeline[4].id == 3);
    assert(result.timeline[4].start == 17);
    assert(result.timeline[4].end == 26);

    const srtf::ScheduleMetrics metrics =
        srtf::compute_metrics(result.processes);
    assert(approx_equal(metrics.average_turnaround, 13.0) == true);
    assert(approx_equal(metrics.average_waiting, 6.5) == true);
    assert(approx_equal(metrics.average_response, 4.25) == true);
}

/**
 * @brief Self-test for simultaneous arrivals and preemption tie-breaking.
 */
void test_simultaneous_and_ties() {
    // Tie-break at t = 0: remaining (2 < 5), then equal remaining by ID.
    const srtf::ScheduleResult simultaneous = srtf::schedule({
        {30, 0, 5},
        {10, 0, 5},
        {20, 0, 2},
    });
    assert(simultaneous.processes.size() == 3);
    assert(simultaneous.processes[0].id == 20);
    assert(simultaneous.processes[0].completion == 2);
    assert(simultaneous.processes[1].id == 10);
    assert(simultaneous.processes[1].completion == 7);
    assert(simultaneous.processes[2].id == 30);
    assert(simultaneous.processes[2].completion == 12);

    // Arrival tie: P2 arrives when P1 has remaining time equal to P2's burst.
    // Earlier arrival (P1) must keep the CPU without preempting.
    const srtf::ScheduleResult no_preempt_on_tie = srtf::schedule({
        {1, 0, 5},
        {2, 2, 3},
    });
    assert(no_preempt_on_tie.timeline.size() == 2);
    assert(no_preempt_on_tie.timeline[0].id == 1);
    assert(no_preempt_on_tie.timeline[0].start == 0);
    assert(no_preempt_on_tie.timeline[0].end == 5);
    assert(no_preempt_on_tie.timeline[1].id == 2);
    assert(no_preempt_on_tie.timeline[1].start == 5);
    assert(no_preempt_on_tie.timeline[1].end == 8);
}

/**
 * @brief Self-test verifying equal burst times reduce to FCFS order.
 */
void test_equal_bursts_fcfs() {
    const srtf::ScheduleResult result = srtf::schedule({
        {3, 4, 5},
        {1, 0, 5},
        {2, 2, 5},
    });
    assert(result.processes.size() == 3);
    assert(result.processes[0].id == 1);
    assert(result.processes[0].completion == 5);
    assert(result.processes[1].id == 2);
    assert(result.processes[1].completion == 10);
    assert(result.processes[2].id == 3);
    assert(result.processes[2].completion == 15);
    assert(result.timeline.size() == 3);
}

/**
 * @brief Self-test for large 64-bit arrival and burst timestamps.
 */
void test_large_timestamps() {
    constexpr std::uint64_t kBase = 1'000'000'000'000ULL;
    const srtf::ScheduleResult result = srtf::schedule({
        {1, kBase, 100'000'000'000ULL},
        {2, kBase + 10'000'000'000ULL, 20'000'000'000ULL},
    });
    assert(result.processes.size() == 2);
    assert(result.processes[0].id == 2);
    assert(result.processes[0].completion == kBase + 30'000'000'000ULL);
    assert(result.processes[1].id == 1);
    assert(result.processes[1].completion == kBase + 120'000'000'000ULL);
}

/**
 * @brief Self-test verifying invalid inputs throw `std::invalid_argument`.
 */
void test_invalid_inputs() {
    bool zero_burst_threw = false;
    try {
        (void)srtf::schedule({{1, 0, 0}});
    } catch (const std::invalid_argument&) {
        zero_burst_threw = true;
    }
    assert(zero_burst_threw == true);

    bool duplicate_id_threw = false;
    try {
        (void)srtf::schedule({{5, 0, 3}, {5, 1, 2}});
    } catch (const std::invalid_argument&) {
        duplicate_id_threw = true;
    }
    assert(duplicate_id_threw == true);
}

/**
 * @brief Runs all deterministic self-tests.
 */
void test() {
    test_empty();
    test_single_late_arrival();
    test_idle_gap();
    test_preemption();
    test_simultaneous_and_ties();
    test_equal_bursts_fcfs();
    test_large_timestamps();
    test_invalid_inputs();
}

}  // namespace

/**
 * @brief Program entry point executing self-tests.
 * @returns 0 on successful exit.
 */
int main() {
    test();
    std::cout << "All tests have successfully passed!\n";
    return 0;
}
/// @endcond
