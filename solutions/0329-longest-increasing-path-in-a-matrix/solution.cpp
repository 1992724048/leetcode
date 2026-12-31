#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

namespace {

constexpr std::array<std::pair<int, int>, 4> neighbor_offsets = {
    std::pair{-1, 0},
    std::pair{1, 0},
    std::pair{0, -1},
    std::pair{0, 1}};

class PathLayerCounter {
public:
    explicit PathLayerCounter(const std::vector<std::vector<int>>& matrix)
        : matrix_(&matrix),
          row_count_(static_cast<int>(matrix.size())),
          col_count_(static_cast<int>(matrix.front().size())),
          larger_neighbor_count_(static_cast<std::size_t>(row_count_) * static_cast<std::size_t>(col_count_), 0) {}

    auto count_layers() -> int {
        count_larger_neighbors();
        seed_sinks();

        int levels = 0;
        while (!ready_.empty()) {
            ++levels;
            expand_one_layer();
        }

        return levels;
    }

private:
    [[nodiscard]] auto inside(const int row, const int col) const -> bool {
        return row >= 0 && row < row_count_ && col >= 0 && col < col_count_;
    }

    [[nodiscard]] auto cell_id(const int row, const int col) const -> std::size_t {
        return (static_cast<std::size_t>(row) * static_cast<std::size_t>(col_count_)) + static_cast<std::size_t>(col);
    }

    [[nodiscard]] auto value_at(const int row, const int col) const -> int {
        return (*matrix_)[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
    }

    void count_larger_neighbors() {
        for (int row = 0; row < row_count_; ++row) {
            for (int col = 0; col < col_count_; ++col) {
                for (const auto& [row_offset, col_offset] : neighbor_offsets) {
                    const int next_row = row + row_offset;
                    const int next_col = col + col_offset;
                    if (inside(next_row, next_col) && value_at(next_row, next_col) > value_at(row, col)) {
                        ++larger_neighbor_count_[cell_id(row, col)];
                    }
                }
            }
        }
    }

    void seed_sinks() {
        for (int row = 0; row < row_count_; ++row) {
            for (int col = 0; col < col_count_; ++col) {
                if (larger_neighbor_count_[cell_id(row, col)] == 0) {
                    ready_.emplace(row, col);
                }
            }
        }
    }

    void expand_one_layer() {
        const std::size_t layer_size = ready_.size();
        for (std::size_t step = 0; step < layer_size; ++step) {
            const auto [row, col] = ready_.front();
            ready_.pop();

            for (const auto& [row_offset, col_offset] : neighbor_offsets) {
                const int prev_row = row + row_offset;
                const int prev_col = col + col_offset;
                if (!inside(prev_row, prev_col) || value_at(prev_row, prev_col) >= value_at(row, col)) {
                    continue;
                }

                const std::size_t prev_cell = cell_id(prev_row, prev_col);
                --larger_neighbor_count_[prev_cell];
                if (larger_neighbor_count_[prev_cell] == 0) {
                    ready_.emplace(prev_row, prev_col);
                }
            }
        }
    }

    const std::vector<std::vector<int>>* matrix_;
    int row_count_;
    int col_count_;
    std::vector<int> larger_neighbor_count_;
    std::queue<std::pair<int, int>> ready_;
};

}  // namespace

class Solution {
public:
    auto longestIncreasingPath(std::vector<std::vector<int>>& matrix) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        PathLayerCounter counter(matrix);
        return counter.count_layers();
    }
};
