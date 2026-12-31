#include <cstddef>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto findDisappearedNumbers(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        for (const int value : nums) {
            const auto index = static_cast<std::size_t>(std::abs(value) - 1);
            int& slot = nums.at(index);
            if (slot > 0) {
                slot = -slot;
            }
        }

        std::vector<int> disappeared;
        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (nums.at(index) > 0) {
                disappeared.push_back(static_cast<int>(index) + 1);
            }
        }

        return disappeared;
    }
};
