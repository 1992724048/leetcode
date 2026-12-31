#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto findLHS(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> sorted = nums;
        std::ranges::sort(sorted);

        int best = 0;
        int previous_value = 0;
        std::size_t previous_count = 0;
        std::size_t index = 0;

        while (index < sorted.size()) {
            const int value = sorted[index];
            std::size_t next = index;
            while (next < sorted.size() && sorted[next] == value) {
                ++next;
            }

            const std::size_t current_count = next - index;
            if (index > 0 && previous_value + 1 == value) {
                best = std::max(best, static_cast<int>(previous_count + current_count));
            }

            previous_value = value;
            previous_count = current_count;
            index = next;
        }

        return best;
    }
};
