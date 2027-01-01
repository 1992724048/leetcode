#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

constexpr int max_value = 500;
constexpr int max_difference = max_value * 2;
constexpr int difference_offset = max_value;

}  // namespace

class Solution {
public:
    auto longestArithSeqLength(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        const std::size_t width = static_cast<std::size_t>(max_difference) + 1;
        std::vector<int> lengths(count * width, 0);
        int best = count >= 2 ? 2 : static_cast<int>(count);
        for (std::size_t current = 1; current < count; ++current) {
            for (std::size_t earlier = 0; earlier < current; ++earlier) {
                const int offset_difference = (nums[current] - nums[earlier]) + difference_offset;
                const auto difference_index = static_cast<std::size_t>(offset_difference);
                const int previous = lengths[(earlier * width) + difference_index];
                const int candidate = previous == 0 ? 2 : previous + 1;
                int& slot = lengths[(current * width) + difference_index];
                slot = std::max(slot, candidate);
                best = std::max(best, slot);
            }
        }

        return best;
    }
};
