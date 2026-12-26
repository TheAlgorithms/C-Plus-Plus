
/**
 * @file
 * @brief 0-1 BFS (Breadth First Search for graphs with binary weights)
 *
 * @details
 * 0-1 BFS finds the shortest distance from a source vertex to every
 * reachable vertex in a graph whose edge weights are either 0 or 1.
 *
 * It uses a deque:
 * - Weight 0: push the adjacent vertex to the front.
 * - Weight 1: push the adjacent vertex to the back.
 *
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 */

#include <algorithm>
#include <cassert>
#include <deque>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace graph {

constexpr int INF = std::numeric_limits<int>::max();

/**
 * @brief Stores shortest distances and parent information.
 */
struct ZeroOneBFSResult {
    std::vector<int> distance;
    std::vector<int> parent;
    int source;
};

/**
 * @brief Finds shortest distances using 0-1 BFS.
 *
 * @param adj Adjacency list where each edge contains (vertex, weight).
 * @param source Starting vertex (0-indexed).
 * @return Distances and parent information for path reconstruction.
 *
 * @throws std::invalid_argument for invalid vertices or edge weights.
 */
ZeroOneBFSResult zero_one_bfs(
    const std::vector<std::vector<std::pair<int, int>>>& adj, int source) {
    const int n = static_cast<int>(adj.size());

    if (source < 0 || source >= n) {
        throw std::invalid_argument("Invalid source vertex");
    }

    // Validate all edges.
    for (const auto& edges : adj) {
        for (const auto& edge : edges) {
            if (edge.first < 0 || edge.first >= n ||
                (edge.second != 0 && edge.second != 1)) {
                throw std::invalid_argument("Invalid edge");
            }
        }
    }

    ZeroOneBFSResult result;
    result.distance.assign(n, INF);
    result.parent.assign(n, -1);
    result.source = source;

    std::deque<std::pair<int, int>> dq;

    result.distance[source] = 0;
    dq.push_front({0, source});

    while (!dq.empty()) {
        int current_distance = dq.front().first;
        int u = dq.front().second;
        dq.pop_front();

        // Ignore outdated entries.
        if (current_distance != result.distance[u]) {
            continue;
        }

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            int new_distance = current_distance + weight;

            if (new_distance < result.distance[v]) {
                result.distance[v] = new_distance;
                result.parent[v] = u;

                if (weight == 0) {
                    dq.push_front({new_distance, v});
                } else {
                    dq.push_back({new_distance, v});
                }
            }
        }
    }

    return result;
}

/**
 * @brief Reconstructs the shortest path from source to destination.
 *
 * @param result Result returned by zero_one_bfs.
 * @param destination Target vertex.
 * @return Shortest path as a vector of vertices, or empty if unreachable.
 */
std::vector<int> reconstruct_path(const ZeroOneBFSResult& result,
                                  int destination) {
    const int n = static_cast<int>(result.distance.size());

    if (destination < 0 || destination >= n || result.source < 0 ||
        result.source >= n || result.parent.size() != result.distance.size()) {
        throw std::invalid_argument("Invalid vertex or result");
    }

    if (result.distance[destination] == INF) {
        return {};
    }

    std::vector<int> path;
    int current = destination;

    // The path cannot contain more than n distinct vertices.
    for (int i = 0; i < n; i++) {
        if (current < 0 || current >= n) {
            return {};
        }

        path.push_back(current);

        if (current == result.source) {
            std::reverse(path.begin(), path.end());
            return path;
        }

        current = result.parent[current];
    }

    return {};
}

}  // namespace graph

/**
 * @brief Tests the 0-1 BFS implementation.
 */

/**
 * @brief Tests the 0-1 BFS implementation.
 */
void tests() {
    std::cout << "Running 0-1 BFS tests...\n";

    // Test 1: General graph with zero and one weighted edges.
    std::vector<std::vector<std::pair<int, int>>> adj(6);

    adj[0].push_back({1, 1});
    adj[0].push_back({2, 0});
    adj[2].push_back({1, 0});
    adj[1].push_back({3, 1});
    adj[2].push_back({3, 1});
    adj[3].push_back({4, 0});

    auto result = graph::zero_one_bfs(adj, 0);

    assert(result.distance[0] == 0);
    assert(result.distance[1] == 0);
    assert(result.distance[2] == 0);
    assert(result.distance[3] == 1);
    assert(result.distance[4] == 1);
    assert(result.distance[5] == graph::INF);

    std::vector<int> expected_path = {0, 2, 3, 4};
    assert(graph::reconstruct_path(result, 4) == expected_path);
    assert(graph::reconstruct_path(result, 5).empty());

    // Test 2: Source and destination are the same.
    assert(graph::reconstruct_path(result, 0) == std::vector<int>{0});

    // Test 3: Graph containing only weight-1 edges.
    std::vector<std::vector<std::pair<int, int>>> ones(4);
    ones[0].push_back({1, 1});
    ones[1].push_back({2, 1});
    ones[2].push_back({3, 1});

    auto ones_result = graph::zero_one_bfs(ones, 0);

    assert(ones_result.distance[0] == 0);
    assert(ones_result.distance[1] == 1);
    assert(ones_result.distance[2] == 2);
    assert(ones_result.distance[3] == 3);

    // Test 4: Multiple consecutive zero-weight edges.
    std::vector<std::vector<std::pair<int, int>>> zeros(4);
    zeros[0].push_back({1, 0});
    zeros[1].push_back({2, 0});
    zeros[2].push_back({3, 0});

    auto zeros_result = graph::zero_one_bfs(zeros, 0);

    assert(zeros_result.distance[3] == 0);
    assert(graph::reconstruct_path(zeros_result, 3) ==
           std::vector<int>({0, 1, 2, 3}));

    // Test 5: Invalid source vertex.
    bool invalid_source = false;

    try {
        graph::zero_one_bfs(adj, 6);
    } catch (const std::invalid_argument&) {
        invalid_source = true;
    }

    assert(invalid_source);

    // Test 6: Invalid edge weight.
    std::vector<std::vector<std::pair<int, int>>> invalid_adj(2);
    invalid_adj[0].push_back({1, 2});

    bool invalid_weight = false;

    try {
        graph::zero_one_bfs(invalid_adj, 0);
    } catch (const std::invalid_argument&) {
        invalid_weight = true;
    }

    assert(invalid_weight);

    // Test 7: Invalid destination vertex.
    bool invalid_destination = false;

    try {
        graph::reconstruct_path(result, 6);
    } catch (const std::invalid_argument&) {
        invalid_destination = true;
    }

    assert(invalid_destination);

    std::cout << "All tests passed!\n";
}

/**
 * @brief Main function.
 */
int main() {
    tests();

    int vertices, edges;

    std::cout << "\nEnter number of vertices and edges: ";
    if (!(std::cin >> vertices >> edges) || vertices <= 0 || edges < 0) {
        return 1;
    }

    std::vector<std::vector<std::pair<int, int>>> adj(vertices);

    std::cout << "Enter directed edges (u v weight), using 0-based vertices:\n";

    for (int i = 0; i < edges; i++) {
        int u, v, w;

        if (!(std::cin >> u >> v >> w) || u < 0 || u >= vertices || v < 0 ||
            v >= vertices) {
            std::cout << "Invalid edge input.\n";
            return 1;
        }

        adj[u].push_back({v, w});
    }

    int source;
    std::cout << "Enter source vertex: ";

    if (!(std::cin >> source)) {
        return 1;
    }

    try {
        auto result = graph::zero_one_bfs(adj, source);

        std::cout << "\nShortest distances from source " << source << ":\n";

        for (int i = 0; i < vertices; i++) {
            std::cout << "Vertex " << i << ": ";

            if (result.distance[i] == graph::INF) {
                std::cout << "Unreachable\n";
            } else {
                std::cout << result.distance[i] << "\n";
            }
        }

        int destination;
        std::cout << "\nEnter destination to reconstruct path: ";

        if (!(std::cin >> destination)) {
            return 1;
        }

        auto path = graph::reconstruct_path(result, destination);

        if (path.empty()) {
            std::cout << "No path exists.\n";
        } else {
            std::cout << "Shortest path: ";

            for (size_t i = 0; i < path.size(); i++) {
                if (i > 0) {
                    std::cout << " -> ";
                }
                std::cout << path[i];
            }

            std::cout << "\n";
        }

    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << "\n";
        return 1;
    }

    return 0;
}
