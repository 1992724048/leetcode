#include <cstddef>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto findDuplicates(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> duplicates;

        for (const int value : nums) {
            const int original = std::abs(value);
            int& slot = nums.at(static_cast<std::size_t>(original - 1));
            if (slot > 0) {
                slot = -slot;
            } else {
                duplicates.push_back(original);
            }
        }

        return duplicates;
    }
};
