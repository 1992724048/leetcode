#include <array>
#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t direction_count = 4;
constexpr std::array<std::array<int, 2>, direction_count> neighbor_offsets{
    std::array<int, 2>{1, 0},
    std::array<int, 2>{-1, 0},
    std::array<int, 2>{0, 1},
    std::array<int, 2>{0, -1},
};

class DisjointSet {
public:
    explicit DisjointSet(const std::size_t count) : parent_(count), weight_(count, 1) {
        for (std::size_t node = 0; node < count; ++node) {
            parent_.at(node) = node;
        }
    }

    auto find(const std::size_t node) -> std::size_t {
        std::size_t root = node;
        while (parent_.at(root) != root) {
            root = parent_.at(root);
        }

        std::size_t current = node;
        while (parent_.at(current) != root) {
            const std::size_t next = parent_.at(current);
            parent_.at(current) = root;
            current = next;
        }

        return root;
    }

    auto unite(const std::size_t first, const std::size_t second) -> void {
        const std::size_t first_root = find(first);
        const std::size_t second_root = find(second);
        if (first_root == second_root) {
            return;
        }

        if (weight_.at(first_root) < weight_.at(second_root)) {
            parent_.at(first_root) = second_root;
            weight_.at(second_root) += weight_.at(first_root);
        } else {
            parent_.at(second_root) = first_root;
            weight_.at(first_root) += weight_.at(second_root);
        }
    }

    auto component_size(const std::size_t node) -> std::size_t {
        return weight_.at(find(node));
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> weight_;
};

auto link_initial_bricks(DisjointSet& dsu, const std::vector<std::vector<int>>& state, const std::size_t roof) -> void {
    const std::size_t row_count = state.size();
    const std::size_t column_count = state.front().size();
    for (std::size_t row = 0; row < row_count; ++row) {
        for (std::size_t column = 0; column < column_count; ++column) {
            if (state.at(row).at(column) == 0) {
                continue;
            }

            const std::size_t cell = (row * column_count) + column;
            if (row == 0) {
                dsu.unite(cell, roof);
            }
            if (column > 0 && state.at(row).at(column - 1) != 0) {
                dsu.unite(cell, cell - 1);
            }
            if (row > 0 && state.at(row - 1).at(column) != 0) {
                dsu.unite(cell, cell - column_count);
            }
        }
    }
}

auto link_restored_neighbors(DisjointSet& dsu, const std::vector<std::vector<int>>& state, const std::size_t row, const std::size_t column) -> void {
    const std::size_t row_count = state.size();
    const std::size_t column_count = state.front().size();
    const std::size_t cell = (row * column_count) + column;
    for (const auto& offset : neighbor_offsets) {
        const int next_row = static_cast<int>(row) + offset.at(0);
        const int next_column = static_cast<int>(column) + offset.at(1);
        if (next_row < 0 || next_column < 0) {
            continue;
        }

        const auto neighbor_row = static_cast<std::size_t>(next_row);
        const auto neighbor_column = static_cast<std::size_t>(next_column);
        if (neighbor_row >= row_count || neighbor_column >= column_count) {
            continue;
        }
        if (state.at(neighbor_row).at(neighbor_column) != 0) {
            dsu.unite(cell, (neighbor_row * column_count) + neighbor_column);
        }
    }
}

}  // namespace

class Solution {
public:
    auto hitBricks(std::vector<std::vector<int>>& grid, std::vector<std::vector<int>>& hits) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter types
        const std::size_t row_count = grid.size();
        const std::size_t column_count = grid.front().size();
        const std::size_t brick_count = row_count * column_count;
        const std::size_t roof = brick_count;

        std::vector<std::vector<int>> state = grid;
        for (const std::vector<int>& hit : hits) {
            state.at(static_cast<std::size_t>(hit.at(0))).at(static_cast<std::size_t>(hit.at(1))) = 0;
        }

        DisjointSet dsu(brick_count + 1);
        link_initial_bricks(dsu, state, roof);

        std::size_t stable = dsu.component_size(roof) - 1;
        std::vector<int> fallen(hits.size(), 0);
        for (std::size_t index = hits.size(); index > 0; --index) {
            const std::size_t hit_index = index - 1;
            const auto row = static_cast<std::size_t>(hits.at(hit_index).at(0));
            const auto column = static_cast<std::size_t>(hits.at(hit_index).at(1));
            if (grid.at(row).at(column) == 0) {
                continue;
            }

            state.at(row).at(column) = 1;
            const std::size_t cell = (row * column_count) + column;
            if (row == 0) {
                dsu.unite(cell, roof);
            }
            link_restored_neighbors(dsu, state, row, column);

            const std::size_t updated = dsu.component_size(roof) - 1;
            if (updated > stable + 1) {
                fallen.at(hit_index) = static_cast<int>((updated - stable) - 1);
            }
            stable = updated;
        }

        return fallen;
    }
};
