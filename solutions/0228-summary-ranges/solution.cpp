#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
public:
    auto summaryRanges(std::vector<int>& nums) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> ranges;
        const std::size_t count = nums.size();

        std::size_t start = 0;
        while (start < count) {
            std::size_t end = start;
            while (end + 1 < count
                && static_cast<std::int64_t>(nums[end]) + 1 == static_cast<std::int64_t>(nums[end + 1])) {
                ++end;
            }

            if (start == end) {
                ranges.push_back(std::to_string(nums[start]));
            } else {
                ranges.push_back(std::to_string(nums[start]) + "->" + std::to_string(nums[end]));
            }

            start = end + 1;
        }

        return ranges;
    }
};
