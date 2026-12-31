#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

struct Position {
    int row;
    int col;
};

struct Tree {
    int height;
    Position position;
};

class PathFinder {
public:
    explicit PathFinder(const std::vector<std::vector<int>>& forest)
        : rows_(static_cast<int>(forest.size())),
          width_(static_cast<int>(forest.front().size()) + 2) {
        const std::size_t padded_size = static_cast<std::size_t>(width_) * static_cast<std::size_t>(rows_ + 2);
        state_.assign(padded_size, kBlocked);
        queue_.resize(static_cast<std::size_t>(rows_) * static_cast<std::size_t>(width_ - 2));

        for (int row = 0; row < rows_; ++row) {
            const std::vector<int>& source_row = forest[static_cast<std::size_t>(row)];
            const int cols = static_cast<int>(source_row.size());
            for (int col = 0; col < cols; ++col) {
                if (source_row[static_cast<std::size_t>(col)] != 0) {
                    state_[padded_index(row + 1, col + 1)] = 0;
                }
            }
        }
    }

    auto shortest_distance(const Position start, const Position goal) -> int {
        if (start.row == goal.row && start.col == goal.col) {
            return 0;
        }

        const std::array<int, 4> neighbor_offsets{-width_, width_, -1, 1};
        const int start_index = padded_index(start.row + 1, start.col + 1);
        const int goal_index = padded_index(goal.row + 1, goal.col + 1);
        ++stamp_;

        std::size_t head = 0;
        std::size_t tail = 0;
        queue_[tail++] = static_cast<std::uint16_t>(start_index);
        state_[start_index] = std::max(state_[start_index], stamp_);
        int steps = 0;

        while (head < tail) {
            ++steps;
            const std::size_t level_end = tail;
            while (head < level_end) {
                const int current = queue_[head++];
                for (const int offset : neighbor_offsets) {
                    const int next = current + offset;
                    if (state_[next] >= stamp_) {
                        continue;
                    }
                    if (next == goal_index) {
                        return steps;
                    }
                    state_[next] = stamp_;
                    queue_[tail++] = static_cast<std::uint16_t>(next);
                }
            }
        }

        return -1;
    }

private:
    [[nodiscard]] auto padded_index(const int row, const int col) const -> int {
        return (row * width_) + col;
    }

    static constexpr std::uint32_t kBlocked = 0xFFFFFFFFU;

    int rows_;
    int width_;
    std::uint32_t stamp_ = 0;
    std::vector<std::uint32_t> state_;
    std::vector<std::uint16_t> queue_;
};

}  // namespace

class Solution {
public:
    auto cutOffTree(std::vector<std::vector<int>>& forest) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<Tree> trees;
        for (std::size_t row = 0; row < forest.size(); ++row) {
            for (std::size_t col = 0; col < forest[row].size(); ++col) {
                if (forest[row][col] > 1) {
                    trees.push_back(Tree{.height = forest[row][col], .position = Position{.row = static_cast<int>(row), .col = static_cast<int>(col)}});
                }
            }
        }

        std::ranges::sort(trees, [](const Tree& first, const Tree& second) -> bool {
            return first.height < second.height;
        });

        PathFinder finder(forest);
        Position current{.row = 0, .col = 0};
        int total_steps = 0;
        for (const Tree& tree : trees) {
            const int steps = finder.shortest_distance(current, tree.position);
            if (steps < 0) {
                return -1;
            }

            total_steps += steps;
            current = tree.position;
        }

        return total_steps;
    }
};
