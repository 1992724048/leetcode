#include <array>
#include <cstddef>
#include <cstdint>
#include <queue>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

constexpr int kGridSize = 1'000'000;
constexpr unsigned int kCoordinateBits = 32;
constexpr std::array<std::pair<int, int>, 4> kDirections{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};

using CellKey = std::uint64_t;

auto encode_cell(const std::pair<int, int>& cell) -> CellKey {
    const auto first = static_cast<CellKey>(static_cast<std::uint32_t>(cell.first));
    const auto second = static_cast<CellKey>(static_cast<std::uint32_t>(cell.second));
    return (first << kCoordinateBits) | second;
}

auto can_escape(const std::unordered_set<CellKey>& blocked, std::size_t area_limit, const std::vector<int>& start, const std::vector<int>& target) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): both endpoints are symmetric maze cells and callers pass the pair in a fixed order
    const CellKey start_key = encode_cell({start[0], start[1]});
    const CellKey target_key = encode_cell({target[0], target[1]});
    std::unordered_set<CellKey> visited;
    visited.insert(start_key);
    std::queue<std::pair<int, int>> pending;
    pending.emplace(start[0], start[1]);

    while (!pending.empty()) {
        if (visited.size() > area_limit) {
            return true;
        }

        const auto [current_x, current_y] = pending.front();
        pending.pop();
        if (encode_cell({current_x, current_y}) == target_key) {
            return true;
        }

        for (const auto& [delta_x, delta_y] : kDirections) {
            const int next_x = current_x + delta_x;
            const int next_y = current_y + delta_y;
            if (next_x < 0 || next_x >= kGridSize || next_y < 0 || next_y >= kGridSize) {
                continue;
            }

            const CellKey next_key = encode_cell({next_x, next_y});
            if (blocked.contains(next_key)) {
                continue;
            }
            if (visited.insert(next_key).second) {
                pending.emplace(next_x, next_y);
            }
        }
    }

    return false;
}

}  // namespace

class Solution {
public:
    auto isEscapePossible(std::vector<std::vector<int>>& blocked, std::vector<int>& source, std::vector<int>& target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<CellKey> blocked_cells;
        blocked_cells.reserve((blocked.size() * 2) + 1);
        for (const std::vector<int>& cell : blocked) {
            blocked_cells.insert(encode_cell({cell[0], cell[1]}));
        }

        const std::size_t area_limit = blocked_cells.size() * blocked_cells.size();
        return can_escape(blocked_cells, area_limit, source, target) && can_escape(blocked_cells, area_limit, target, source);  // NOLINT(readability-suspicious-call-argument): both search directions are intentional
    }
};
