#include <algorithm>
#include <vector>

class Solution {
public:
    auto maxWidthRamp(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int value_count = static_cast<int>(nums.size());
        std::vector<int> left_candidates;
        for (int index = 0; index < value_count; ++index) {
            if (left_candidates.empty() || nums[index] < nums[left_candidates.back()]) {
                left_candidates.push_back(index);
            }
        }

        int best_width = 0;
        for (int right = value_count - 1; right >= 0 && !left_candidates.empty(); --right) {
            while (!left_candidates.empty() && nums[left_candidates.back()] <= nums[right]) {
                best_width = std::max(best_width, right - left_candidates.back());
                left_candidates.pop_back();
            }
        }

        return best_width;
    }
};
