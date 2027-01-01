#include <array>
#include <cstddef>
#include <queue>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace {

struct SwapEdge {
    std::size_t first;
    std::size_t second;
};

}  // namespace

class Solution {
public:
    auto slidingPuzzle(std::vector<std::vector<int>>& board) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t cell_count = 6;
        std::string start;
        start.reserve(cell_count);
        for (const auto& row : board) {
            for (const int value : row) {
                start.push_back(static_cast<char>('0' + value));
            }
        }

        constexpr std::string_view target = "123450";
        if (start == target) {
            return 0;
        }

        constexpr std::array<SwapEdge, 7> swap_edges{
            SwapEdge{.first = 0, .second = 1},
            SwapEdge{.first = 0, .second = 3},
            SwapEdge{.first = 1, .second = 2},
            SwapEdge{.first = 1, .second = 4},
            SwapEdge{.first = 2, .second = 5},
            SwapEdge{.first = 3, .second = 4},
            SwapEdge{.first = 4, .second = 5},
        };

        std::unordered_map<std::string, int> distances;
        distances.emplace(start, 0);
        std::queue<std::string> pending;
        pending.push(start);

        while (!pending.empty()) {
            std::string current = pending.front();
            pending.pop();
            const int current_distance = distances.find(current)->second;

            for (const auto& [left, right] : swap_edges) {
                if (current[left] != '0' && current[right] != '0') {
                    continue;
                }

                std::string next = current;
                std::swap(next[left], next[right]);
                if (distances.contains(next)) {
                    continue;
                }
                if (next == target) {
                    return current_distance + 1;
                }

                distances.emplace(next, current_distance + 1);
                pending.push(next);
            }
        }

        return -1;
    }
};
