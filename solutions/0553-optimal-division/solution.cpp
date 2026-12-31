#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto optimalDivision(std::vector<int>& nums) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::string expression = std::to_string(nums.at(0));
        if (count == 1) {
            return expression;
        }

        if (count == 2) {
            return expression + "/" + std::to_string(nums.at(1));
        }

        expression += "/(";
        for (std::size_t index = 1; index < count; ++index) {
            if (index > 1) {
                expression += "/";
            }
            expression += std::to_string(nums.at(index));
        }
        expression += ")";

        return expression;
    }
};
