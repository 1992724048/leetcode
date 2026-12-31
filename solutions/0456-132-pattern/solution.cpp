#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto find132pattern(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> candidates;
        candidates.reserve(nums.size());
        int third = std::numeric_limits<int>::min();

        for (std::size_t position = nums.size(); position > 0; --position) {
            const int value = nums.at(position - 1);
            if (value < third) {
                return true;
            }

            while (!candidates.empty() && candidates.back() < value) {
                third = candidates.back();
                candidates.pop_back();
            }
            candidates.push_back(value);
        }

        return false;
    }
};
