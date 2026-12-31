#include <algorithm>
#include <utility>
#include <vector>

class Solution {
public:
    auto reconstructQueue(std::vector<std::vector<int>>& people) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::vector<std::pair<int, int>> ordered;
        ordered.reserve(people.size());
        for (const auto& person : people) {
            ordered.emplace_back(-person[0], person[1]);
        }

        // Negated height makes the default ascending pair order place taller people first.
        std::ranges::sort(ordered);

        std::vector<std::vector<int>> queue;
        queue.reserve(people.size());
        for (const auto& [neg_height, ahead] : ordered) {
            const auto height = -neg_height;
            queue.insert(queue.begin() + ahead, std::vector<int>{height, ahead});
        }

        return queue;
    }
};
