#include <algorithm>
#include <array>
#include <cstddef>
#include <queue>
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

auto shortest_path(const std::vector<std::vector<int>>& forest, const Position start, const Position goal) -> int {  // NOLINT(bugprone-easily-swappable-parameters): the path distance is symmetric, endpoints are start and goal
    const int rows = static_cast<int>(forest.size());
    const int cols = static_cast<int>(forest.front().size());
    const std::size_t cell_count = static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols);
    const auto width = static_cast<std::size_t>(cols);
    const auto start_index = (static_cast<std::size_t>(start.row) * width) + static_cast<std::size_t>(start.col);
    const auto goal_index = (static_cast<std::size_t>(goal.row) * width) + static_cast<std::size_t>(goal.col);
    std::vector<int> distance(cell_count, -1);
    std::queue<std::size_t> pending;
    distance[start_index] = 0;
    pending.push(start_index);

    constexpr std::array<int, 4> row_delta{-1, 1, 0, 0};
    constexpr std::array<int, 4> col_delta{0, 0, -1, 1};
    while (!pending.empty()) {
        const std::size_t current = pending.front();
        pending.pop();
        if (current == goal_index) {
            return distance[current];
        }

        const int row = static_cast<int>(current) / cols;
        const int col = static_cast<int>(current) % cols;
        for (std::size_t direction = 0; direction < row_delta.size(); ++direction) {
            const int next_row = row + row_delta.at(direction);
            const int next_col = col + col_delta.at(direction);
            if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) {
                continue;
            }
            if (forest[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] == 0) {
                continue;
            }

            const auto next_index = (static_cast<std::size_t>(next_row) * width) + static_cast<std::size_t>(next_col);
            if (distance[next_index] != -1) {
                continue;
            }

            distance[next_index] = distance[current] + 1;
            pending.push(next_index);
        }
    }

    return -1;
}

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

        Position current{.row = 0, .col = 0};
        int total_steps = 0;
        for (const Tree& tree : trees) {
            const int steps = shortest_path(forest, current, tree.position);
            if (steps < 0) {
                return -1;
            }

            total_steps += steps;
            current = tree.position;
        }

        return total_steps;
    }
};
