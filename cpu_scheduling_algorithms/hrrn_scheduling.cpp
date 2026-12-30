/**
 * @file
 * @brief Non-preemptive [Highest Response Ratio
 * Next](https://en.wikipedia.org/wiki/Highest_response_ratio_next) scheduling.
 * @details When the CPU becomes free, select the ready process with the
 * largest (waiting time + burst time) / burst time. A longer wait raises
 * a process's priority, even if its burst is long.
 */
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

/**
 * @namespace cpu_scheduling_algorithms
 * @brief CPU scheduling algorithms
 */
namespace cpu_scheduling_algorithms {
/** @brief Arrival time and required CPU time in the same units. */
struct Process {
    uint32_t arrival;  ///< Time when the process becomes ready.
    uint32_t burst;    ///< CPU time required to complete the process.
};

/**
 * @brief Compare response ratios at a time when both processes are ready.
 * @details Subtract the common 1, then compare the integer and fractional
 * parts of wait / burst. Only 32-bit remainders and bursts are multiplied.
 */
static bool higher_ratio(const Process &a, const Process &b, uint64_t now) {
    const auto wait_a = now - a.arrival;
    const auto wait_b = now - b.arrival;
    if (wait_a / a.burst != wait_b / b.burst) {
        return wait_a / a.burst > wait_b / b.burst;
    }
    return (wait_a % a.burst) * b.burst > (wait_b % b.burst) * a.burst;
}

/**
 * @brief Schedule each process to completion in HRRN order.
 * @param processes Jobs in input order, with positive burst times.
 * @return Zero-based process indices in execution order.
 * @throws std::invalid_argument if a burst is zero.
 * @details Break ties by arrival time, then by input order. Each dispatch
 * scans the remaining jobs, taking O(n^2) time overall and O(n) extra space.
 */
std::vector<std::size_t> hrrn(const std::vector<Process> &processes) {
    const auto n = processes.size();
    std::vector<bool> done(n, false);
    std::vector<std::size_t> order;
    uint64_t now = 0;
    for (const auto &job : processes) {
        if (job.burst == 0) {
            throw std::invalid_argument("Burst time must be positive");
        }
    }

    while (order.size() < n) {
        auto best = n;
        uint32_t next_arrival = UINT32_MAX;
        for (std::size_t i = 0; i < n; ++i) {
            if (done[i]) {
                continue;
            }
            const auto &job = processes[i];
            if (job.arrival > now) {
                if (job.arrival < next_arrival) {
                    next_arrival = job.arrival;
                }
                continue;
            }
            if (best == n || higher_ratio(job, processes[best], now) ||
                (job.arrival < processes[best].arrival &&
                 !higher_ratio(processes[best], job, now))) {
                best = i;
            }
        }
        if (best == n) {
            now = next_arrival;
            continue;
        }
        order.push_back(best);
        done[best] = true;
        now += processes[best].burst;
    }
    return order;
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
    return 0;
}
/// @endcond
