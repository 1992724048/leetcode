#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr int kGridSize = 1'000'000;
constexpr unsigned int kCoordinateBits = 20;
constexpr std::uint64_t kCoordinateMask = (std::uint64_t{1} << kCoordinateBits) - 1;
constexpr std::size_t kStorageSlack = 16;

struct MazeGraph {
    std::vector<std::uint64_t> cells;
    std::vector<int> column_xs;
    std::vector<int> offsets;
    std::vector<int> interval_low;
    std::vector<int> interval_high;
    std::vector<int> gap_nodes;
    std::vector<int> parents;
    int cell_count = 0;
    int column_count = 0;
    int interval_count = 0;
    int node_count = 0;

    template <typename ValueType>
    static void ensure_storage(std::vector<ValueType>& buffer, const std::size_t needed) {
        if (buffer.size() < needed) {
            buffer.resize(std::max(needed, (buffer.size() * 2) + kStorageSlack));
        }
    }

    [[nodiscard]] auto prepare(const std::vector<std::vector<int>>& blocked) -> bool {
        const std::size_t count = blocked.size();
        if (count == 0) {
            cell_count = 0;
            return false;
        }

        ensure_storage(cells, count);
        for (std::size_t index = 0; index < count; ++index) {
            const std::vector<int>& cell = blocked[index];
            cells[index] = (static_cast<std::uint64_t>(cell[0]) << kCoordinateBits) | static_cast<std::uint64_t>(cell[1]);
        }

        const auto sorted_end = cells.begin() + static_cast<std::ptrdiff_t>(count);
        std::sort(cells.begin(), sorted_end);
        const auto unique_end = std::unique(cells.begin(), sorted_end);
        cell_count = static_cast<int>(unique_end - cells.begin());

        const auto distinct = static_cast<std::size_t>(cell_count);
        ensure_storage(column_xs, distinct);
        ensure_storage(offsets, distinct + 1);
        ensure_storage(interval_low, (distinct * 2) + 1);
        ensure_storage(interval_high, (distinct * 2) + 1);
        ensure_storage(gap_nodes, distinct + 2);
        ensure_storage(parents, (distinct * 3) + 2);
        return true;
    }

    [[nodiscard]] auto find_root(int node) -> int {
        while (parents[node] != node) {
            parents[node] = parents[parents[node]];
            node = parents[node];
        }

        return node;
    }

    void unite(int first, int second) {  // NOLINT(bugprone-easily-swappable-parameters): both operands of a union are interchangeable
        const int first_root = find_root(first);
        const int second_root = find_root(second);
        if (first_root != second_root) {
            parents[first_root] = second_root;
        }
    }

    void build_columns() {
        offsets[0] = 0;
        column_count = 0;
        interval_count = 0;
        int index = 0;
        while (index < cell_count) {
            const int column_x = static_cast<int>(cells[static_cast<std::size_t>(index)] >> kCoordinateBits);
            column_xs[column_count] = column_x;
            ++column_count;
            const std::uint64_t next_column = (static_cast<std::uint64_t>(column_x) + 1) << kCoordinateBits;

            int next_free_y = 0;
            while (index < cell_count && cells[static_cast<std::size_t>(index)] < next_column) {
                const int blocked_y = static_cast<int>(cells[static_cast<std::size_t>(index)] & kCoordinateMask);
                if (next_free_y < blocked_y) {
                    interval_low[interval_count] = next_free_y;
                    interval_high[interval_count] = blocked_y - 1;
                    ++interval_count;
                }

                next_free_y = blocked_y + 1;
                ++index;
            }

            if (next_free_y < kGridSize) {
                interval_low[interval_count] = next_free_y;
                interval_high[interval_count] = kGridSize - 1;
                ++interval_count;
            }

            offsets[column_count] = interval_count;
        }
    }

    void link_gap_columns() {
        for (int gap = 0; gap <= column_count; ++gap) {
            gap_nodes[gap] = -1;
        }

        node_count = interval_count;
        for (int gap = 0; gap <= column_count; ++gap) {
            bool gap_exists = false;
            if (gap == 0) {
                gap_exists = column_xs[0] > 0;
            } else if (gap == column_count) {
                gap_exists = column_xs[column_count - 1] < kGridSize - 1;
            } else {
                gap_exists = column_xs[gap] - column_xs[gap - 1] > 1;
            }

            if (gap_exists) {
                gap_nodes[gap] = node_count;
                ++node_count;
            }
        }

        for (int id = 0; id < node_count; ++id) {
            parents[id] = id;
        }

        for (int column = 0; column < column_count; ++column) {
            const int left_gap = gap_nodes[column];
            const int right_gap = gap_nodes[column + 1];
            if (left_gap == -1 && right_gap == -1) {
                continue;
            }

            if (left_gap != -1 && right_gap != -1) {
                const int left_root = find_root(left_gap);
                const int right_root = find_root(right_gap);
                if (left_root != right_root) {
                    parents[right_root] = left_root;
                }
            }

            const int anchor = left_gap != -1 ? find_root(left_gap) : find_root(right_gap);
            for (int id = offsets[column]; id < offsets[column + 1]; ++id) {
                parents[id] = anchor;
            }
        }
    }

    void link_adjacent_columns() {
        for (int column = 0; column + 1 < column_count; ++column) {
            if (column_xs[column + 1] != column_xs[column] + 1) {
                continue;
            }

            int left = offsets[column];
            const int left_end = offsets[column + 1];
            int right = offsets[column + 1];
            const int right_end = offsets[column + 2];
            while (left < left_end && right < right_end) {
                if (interval_low[left] <= interval_high[right] && interval_low[right] <= interval_high[left]) {
                    unite(left, right);
                }

                if (interval_high[left] < interval_high[right]) {
                    ++left;
                } else if (interval_high[right] < interval_high[left]) {
                    ++right;
                } else {
                    ++left;
                    ++right;
                }
            }
        }
    }

    [[nodiscard]] auto locate_node(const std::vector<int>& point) const -> int {
        const int point_x = point[0];
        const int point_y = point[1];
        const auto found = std::lower_bound(column_xs.begin(), column_xs.begin() + column_count, point_x);
        if (found == column_xs.begin() + column_count || *found != point_x) {
            const int gap = static_cast<int>(found - column_xs.begin());
            return gap_nodes[gap];
        }

        const int column = static_cast<int>(found - column_xs.begin());
        for (int id = offsets[column]; id < offsets[column + 1]; ++id) {
            if (interval_low[id] <= point_y && point_y <= interval_high[id]) {
                return id;
            }
        }

        return -1;
    }
};

auto solve_maze(const std::vector<std::vector<int>>& blocked, const std::vector<int>& source, const std::vector<int>& target) -> bool {
    thread_local MazeGraph graph;
    if (!graph.prepare(blocked)) {
        return true;
    }

    graph.build_columns();
    graph.link_gap_columns();
    graph.link_adjacent_columns();
    const int source_node = graph.locate_node(source);
    const int target_node = graph.locate_node(target);
    if (source_node < 0 || target_node < 0) {
        return false;
    }

    return graph.find_root(source_node) == graph.find_root(target_node);
}

}  // namespace

class Solution {
public:
    auto isEscapePossible(std::vector<std::vector<int>>& blocked, std::vector<int>& source, std::vector<int>& target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return solve_maze(blocked, source, target);
    }
};
