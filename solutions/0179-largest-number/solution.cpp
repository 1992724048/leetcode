#include <algorithm>
#include <string>
#include <vector>

class Solution {
public:
    auto largestNumber(std::vector<int>& nums) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> parts;
        parts.reserve(nums.size());
        for (const int value : nums) {
            parts.push_back(std::to_string(value));
        }

        std::ranges::sort(parts, [](const std::string& lhs, const std::string& rhs) -> bool {
            return lhs + rhs > rhs + lhs;
        });

        std::string largest;
        for (const std::string& part : parts) {
            largest += part;
        }

        if (largest.front() == '0') {
            return "0";
        }

        return largest;
    }
};
