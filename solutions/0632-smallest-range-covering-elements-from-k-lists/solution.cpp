#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <vector>

class Solution {
public:
    auto smallestRange(std::vector<std::vector<int>>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        using Entry = std::tuple<int, std::size_t, std::size_t>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<>> heap;

        int current_max = std::numeric_limits<int>::min();
        for (std::size_t list_index = 0; list_index < nums.size(); ++list_index) {
            const int value = nums[list_index][0];
            heap.emplace(value, list_index, 0);
            current_max = std::max(current_max, value);
        }

        int best_left = 0;
        int best_right = std::numeric_limits<int>::max();
        while (heap.size() == nums.size()) {
            const auto [value, list_index, element_index] = heap.top();
            heap.pop();

            if (current_max - value < best_right - best_left) {
                best_left = value;
                best_right = current_max;
            }

            const std::size_t next_index = element_index + 1;
            if (next_index < nums[list_index].size()) {
                const int next_value = nums[list_index][next_index];
                heap.emplace(next_value, list_index, next_index);
                current_max = std::max(current_max, next_value);
            }
        }

        return {best_left, best_right};
    }
};
