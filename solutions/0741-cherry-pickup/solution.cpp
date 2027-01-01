#include <algorithm>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

namespace {

constexpr int invalid_score = std::numeric_limits<int>::min() / 2;

auto best_previous_score(const std::vector<std::vector<int>>& states, int row_a, int row_b) -> int {
    int best = invalid_score;
    for (int previous_a = row_a - 1; previous_a <= row_a; ++previous_a) {
        for (int previous_b = row_b - 1; previous_b <= row_b; ++previous_b) {
            if (previous_a < 0 || previous_b < 0) {
                continue;
            }

            const auto index_a = static_cast<std::size_t>(previous_a);
            const auto index_b = static_cast<std::size_t>(previous_b);
            best = std::max(best, states[index_a][index_b]);
        }
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto cherryPickup(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int size = static_cast<int>(grid.size());
        const auto dimension = static_cast<std::size_t>(size);
        std::vector<std::vector<int>> states(dimension, std::vector<int>(dimension, invalid_score));
        states[0][0] = grid[0][0];

        for (int step = 1; step <= 2 * (size - 1); ++step) {
            std::vector<std::vector<int>> next(dimension, std::vector<int>(dimension, invalid_score));
            const int row_min = std::max(0, step - (size - 1));
            const int row_max = std::min(step, size - 1);
            for (int row_a = row_min; row_a <= row_max; ++row_a) {
                const auto column_a = static_cast<std::size_t>(step - row_a);
                if (grid[static_cast<std::size_t>(row_a)][column_a] == -1) {
                    continue;
                }

                for (int row_b = row_min; row_b <= row_max; ++row_b) {
                    const auto column_b = static_cast<std::size_t>(step - row_b);
                    if (grid[static_cast<std::size_t>(row_b)][column_b] == -1) {
                        continue;
                    }

                    const int best = best_previous_score(states, row_a, row_b);
                    if (best == invalid_score) {
                        continue;
                    }

                    const int first_gain = grid[static_cast<std::size_t>(row_a)][column_a];
                    const int second_gain = row_a == row_b ? 0 : grid[static_cast<std::size_t>(row_b)][column_b];
                    next[static_cast<std::size_t>(row_a)][static_cast<std::size_t>(row_b)] = best + first_gain + second_gain;
                }
            }
            states = std::move(next);
        }

        return std::max(0, states[dimension - 1][dimension - 1]);
    }
};
