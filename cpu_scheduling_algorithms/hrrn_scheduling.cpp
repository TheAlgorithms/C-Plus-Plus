/**
 * @file
 * @brief Non-preemptive [Highest Response Ratio
 * Next](https://en.wikipedia.org/wiki/Highest_response_ratio_next) scheduling.
 * @details When the CPU becomes free, select the ready process with the
 * largest (waiting time + burst time) / burst time. A longer wait raises
 * a process's priority, even if its burst is long.
 * @author [Kevin Tepeque Lagunas](https://github.com/YokuNK)
 */
#include <algorithm>  /// for std::partition, std::min_element, std::max_element
#include <cassert>    /// for assert
#include <cstddef>    /// for std::size_t
#include <cstdint>    /// for uint32_t, uint64_t and UINT32_MAX
#include <iomanip>    /// for std::setw
#include <iostream>   /// for std::cout and std::ostream
#include <sstream>    /// for std::ostringstream
#include <stdexcept>  /// for std::invalid_argument
#include <string>     /// for std::to_string
#include <vector>     /// for std::vector

/**
 * @namespace cpu_scheduling_algorithms
 * @brief CPU scheduling algorithms
 */
namespace cpu_scheduling_algorithms {
/** @brief Process control block. All times use the same units. */
struct Process {
    uint32_t arrival;         ///< First entry into the ready queue.
    uint32_t burst;           ///< CPU time required to complete the process.
    std::size_t id = 0;       ///< Zero-based index in the input.
    uint64_t start = 0;       ///< Time of the first CPU dispatch.
    uint64_t waiting = 0;     ///< Time spent in the ready queue so far.
    uint64_t response = 0;    ///< Time from arrival to first dispatch.
    uint64_t turnaround = 0;  ///< Time from arrival to completion.

    /**
     * @brief Order ready processes by HRRN priority at the same instant.
     * @details For positive bursts, compare waiting / burst without the
     * common 1. Compare whole parts first so that the cross products of
     * remainders and bursts fit in 64 bits. Earlier arrivals win ties,
     * followed by the smaller input index.
     */
    bool operator<(const Process &other) const {
        if (waiting / burst != other.waiting / other.burst) {
            return waiting / burst < other.waiting / other.burst;
        }
        const auto lhs = (waiting % burst) * other.burst;
        const auto rhs = (other.waiting % other.burst) * burst;
        if (lhs != rhs) {
            return lhs < rhs;
        }
        return arrival != other.arrival ? arrival > other.arrival
                                        : id > other.id;
    }

    bool operator>(const Process &other) const { return other < *this; }
    bool operator<=(const Process &other) const { return !(other < *this); }
    bool operator>=(const Process &other) const { return !(*this < other); }
    bool operator==(const Process &other) const {
        return !(*this < other) && !(other < *this);
    }
    bool operator!=(const Process &other) const { return !(*this == other); }
};

/**
 * @brief Schedule each process to completion in HRRN order.
 * @param pending Jobs in input order. Only arrival and burst are inputs.
 * @return Completed processes in execution order, with their timing metrics.
 * @throws std::invalid_argument if a burst is zero.
 * @details Each dispatch scans the remaining jobs, taking O(n^2) time
 * overall and O(n) extra space.
 */
std::vector<Process> schedule_hrrn(std::vector<Process> pending) {
    for (std::size_t i = 0; i < pending.size(); ++i) {
        if (pending[i].burst == 0) {
            throw std::invalid_argument("Burst time must be positive");
        }
        pending[i].id = i;
    }

    std::vector<Process> completed;
    uint64_t now = 0;
    while (!pending.empty()) {
        const auto ready_end = std::partition(
            pending.begin(), pending.end(),
            [now](const Process &p) { return p.arrival <= now; });
        if (ready_end == pending.begin()) {
            // The CPU is idle until the next arrival.
            now = std::min_element(pending.begin(), pending.end(),
                                   [](const Process &a, const Process &b) {
                                       return a.arrival < b.arrival;
                                   })
                      ->arrival;
            continue;
        }
        for (auto it = pending.begin(); it != ready_end; ++it) {
            it->waiting = now - it->arrival;
        }
        const auto best = std::max_element(pending.begin(), ready_end);
        best->start = now;
        // With no preemption, all waiting occurs before the first dispatch.
        best->response = best->waiting;
        now += best->burst;
        best->turnaround = now - best->arrival;
        completed.push_back(*best);
        pending.erase(best);
    }
    return completed;
}

/** @brief Return the zero-based process indices in HRRN execution order. */
std::vector<std::size_t> hrrn(const std::vector<Process> &processes) {
    std::vector<std::size_t> order;
    for (const auto &p : schedule_hrrn(processes)) {
        order.push_back(p.id);
    }
    return order;
}

/** @brief Print the timing metrics in execution order. */
void print_table(const std::vector<Process> &completed, std::ostream &out) {
    out << "PID   Arrival     Burst     Start   Waiting  Response  "
           "Turnaround\n";
    for (const auto &p : completed) {
        out << std::setw(3) << ("P" + std::to_string(p.id)) << ' '
            << std::setw(9) << p.arrival << ' ' << std::setw(9) << p.burst
            << ' ' << std::setw(9) << p.start << ' ' << std::setw(9)
            << p.waiting << ' ' << std::setw(9) << p.response << ' '
            << std::setw(11) << p.turnaround << '\n';
    }
}

/** @brief Draw a compact Gantt chart with exact boundaries (not to scale). */
void print_gantt(const std::vector<Process> &completed, std::ostream &out) {
    uint64_t end = 0;
    out << "Gantt chart\n0";
    for (const auto &p : completed) {
        if (end < p.start) {
            out << " | Idle | " << p.start;
        }
        end = p.start + p.burst;
        out << " | P" << p.id << " | " << end;
    }
    out << '\n';
}
}  // namespace cpu_scheduling_algorithms

/// @cond test
/** @brief Check waiting priorities, idle gaps, ties and invalid bursts. */
static void test() {
    using cpu_scheduling_algorithms::hrrn;
    using Order = std::vector<std::size_t>;
    assert(hrrn({}).empty());
    assert((hrrn({{8, 2}, {2, 1}}) == Order{1, 0}));
    assert((hrrn({{0, 5}, {0, 5}, {0, 5}}) == Order{0, 1, 2}));
    // At time 6, both waiting jobs have ratio 2. The earlier arrival wins.
    assert((hrrn({{0, 6}, {4, 2}, {2, 4}}) == Order{0, 2, 1}));
    // At time 5, the last job has ratio 1.75 versus 1.5 for the second.
    assert((hrrn({{0, 5}, {1, 8}, {2, 4}}) == Order{0, 2, 1}));
    // A long wait can give a longer job priority over a shorter one.
    assert((hrrn({{0, 10}, {9, 2}, {1, 6}}) == Order{0, 2, 1}));
    assert((hrrn({{0, UINT32_MAX}, {1, 2}, {2, 3}}) == Order{0, 1, 2}));
    using cpu_scheduling_algorithms::schedule_hrrn;
    const auto jobs = schedule_hrrn({{0, 5}, {1, 8}, {2, 4}});
    assert(jobs[1].id == 2 && jobs[1].start == 5);
    assert(jobs[1].waiting == 3 && jobs[1].response == 3);
    assert(jobs[1].turnaround == 7 && jobs[2].turnaround == 16);
    const auto large = schedule_hrrn({{0, UINT32_MAX}, {0, 1}, {0, 1}});
    assert(large[2].start == uint64_t{UINT32_MAX} + 1);

    const cpu_scheduling_algorithms::Process a{0, 2, 0, 0, 4};
    const cpu_scheduling_algorithms::Process b{1, 2, 1, 0, 3};
    assert(a > b && b < a && a != b);
    assert(a >= a && a <= a && a == a);

    std::ostringstream chart;
    print_gantt(schedule_hrrn({{8, 2}, {2, 1}}), chart);
    assert(chart.str() ==
           "Gantt chart\n0 | Idle | 2 | P1 | 3 | Idle | 8 | P0 | 10\n");
    try {
        hrrn({{0, 0}});
        assert(false);
    } catch (const std::invalid_argument &) {
        // Expected for a zero burst.
    }
}

/** @brief Run the scheduling examples. */
int main() {
    test();
    const auto jobs = cpu_scheduling_algorithms::schedule_hrrn(
        {{0, 5}, {1, 8}, {2, 4}, {20, 2}});
    print_table(jobs, std::cout);
    print_gantt(jobs, std::cout);
    return 0;
}
/// @endcond
