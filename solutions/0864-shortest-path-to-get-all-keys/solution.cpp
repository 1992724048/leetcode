#include <algorithm>
#include <array>
#include <cstddef>
#include <queue>
#include <string>
#include <vector>

class Solution {
public:
    auto shortestPathAllKeys(std::vector<std::string>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = grid.size();
        const std::size_t column_count = grid[0].size();
        const GridInfo info = inspect_grid(grid);
        if (info.key_count == 0) {
            return 0;
        }

        constexpr std::size_t kMaskCount = 64;
        const unsigned all_keys = (1U << static_cast<unsigned>(info.key_count)) - 1U;
        const std::size_t cell_count = row_count * column_count;
        const int row_limit = static_cast<int>(row_count);
        const int column_limit = static_cast<int>(column_count);
        constexpr std::array<int, 4> kRowDelta{-1, 1, 0, 0};
        constexpr std::array<int, 4> kColumnDelta{0, 0, -1, 1};

        std::vector<int> distances(cell_count * kMaskCount, -1);
        std::queue<int> frontier;
        const std::size_t start_position = (info.start_row * column_count) + info.start_column;
        const int start_state = static_cast<int>(start_position * kMaskCount);
        distances[static_cast<std::size_t>(start_state)] = 0;
        frontier.push(start_state);

        while (!frontier.empty()) {
            const int state = frontier.front();
            frontier.pop();
            const std::size_t position = static_cast<std::size_t>(state) / kMaskCount;
            const unsigned keys = static_cast<unsigned>(state) % static_cast<unsigned>(kMaskCount);
            const int row = static_cast<int>(position) / column_limit;
            const int column = static_cast<int>(position) % column_limit;
            const int steps = distances[static_cast<std::size_t>(state)];

            for (std::size_t direction = 0; direction < kRowDelta.size(); ++direction) {
                const int next_row = row + kRowDelta.at(direction);
                const int next_column = column + kColumnDelta.at(direction);
                if (next_row < 0 || next_row >= row_limit || next_column < 0 || next_column >= column_limit) {
                    continue;
                }

                const char cell = grid.at(static_cast<std::size_t>(next_row)).at(static_cast<std::size_t>(next_column));
                if (!can_enter(cell, keys)) {
                    continue;
                }

                const unsigned next_keys = collect_key(cell, keys);
                if (next_keys == all_keys) {
                    return steps + 1;
                }

                const std::size_t next_position = (static_cast<std::size_t>(next_row) * column_count) + static_cast<std::size_t>(next_column);
                const int next_state = static_cast<int>((next_position * kMaskCount) + next_keys);
                if (distances[static_cast<std::size_t>(next_state)] != -1) {
                    continue;
                }
                distances[static_cast<std::size_t>(next_state)] = steps + 1;
                frontier.push(next_state);
            }
        }

        return -1;
    }

private:
    struct GridInfo {
        int key_count;
        std::size_t start_row;
        std::size_t start_column;
    };

    static auto inspect_grid(const std::vector<std::string>& grid) -> GridInfo {
        GridInfo info{.key_count = 0, .start_row = 0, .start_column = 0};
        for (std::size_t row = 0; row < grid.size(); ++row) {
            for (std::size_t column = 0; column < grid.at(row).size(); ++column) {
                const char cell = grid.at(row).at(column);
                if (cell == '@') {
                    info.start_row = row;
                    info.start_column = column;
                } else if (cell >= 'a' && cell <= 'f') {
                    info.key_count = std::max(info.key_count, static_cast<int>(cell - 'a') + 1);
                }
            }
        }

        return info;
    }

    static auto can_enter(char cell, unsigned keys) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): cell is the grid character and keys is the collected key mask
        if (cell == '#') {
            return false;
        }
        if (cell >= 'A' && cell <= 'F') {
            const unsigned lock_bit = 1U << static_cast<unsigned>(cell - 'A');
            return (keys & lock_bit) != 0;
        }

        return true;
    }

    static auto collect_key(char cell, unsigned keys) -> unsigned {
        if (cell >= 'a' && cell <= 'f') {
            return keys | (1U << static_cast<unsigned>(cell - 'a'));
        }

        return keys;
    }
};
