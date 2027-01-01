#include <cstddef>
#include <unordered_map>
#include <vector>

namespace {

auto encode_cells(const std::vector<int>& cells) -> int {
    int state = 0;
    for (const int cell : cells) {
        state = (state * 2) + cell;
    }
    return state;
}

auto step_cells(const std::vector<int>& cells) -> std::vector<int> {
    std::vector<int> next_state(cells.size(), 0);
    for (std::size_t index = 1; index + 1 < cells.size(); ++index) {
        if (cells[index - 1] == cells[index + 1]) {
            next_state[index] = 1;
        }
    }
    return next_state;
}

}  // namespace

class Solution {
public:
    auto prisonAfterNDays(std::vector<int>& cells, int n) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function with fixed parameter names
        std::unordered_map<int, int> first_seen;
        std::vector<int> current = cells;
        int day = 0;

        while (day < n) {
            const int state = encode_cells(current);
            const auto found = first_seen.find(state);
            if (found != first_seen.end()) {
                const int cycle_length = day - found->second;
                const int remaining = (n - day) % cycle_length;
                for (int step = 0; step < remaining; ++step) {
                    current = step_cells(current);
                }
                return current;
            }

            first_seen.emplace(state, day);
            current = step_cells(current);
            ++day;
        }

        return current;
    }
};
