#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto leastBricks(std::vector<std::vector<int>>& wall) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::int64_t, int> edge_counts;
        int max_shared_edges = 0;

        for (const std::vector<int>& row : wall) {
            std::int64_t prefix_width = 0;
            const std::size_t last_brick = row.size() - 1;
            for (std::size_t index = 0; index < last_brick; ++index) {
                prefix_width += row.at(index);
                int& count = edge_counts[prefix_width];
                ++count;
                max_shared_edges = std::max(max_shared_edges, count);
            }
        }

        return static_cast<int>(wall.size()) - max_shared_edges;
    }
};
