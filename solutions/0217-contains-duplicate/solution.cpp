#include <unordered_set>
#include <vector>

class Solution {
public:
    auto containsDuplicate(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<int> seen;
        seen.reserve(nums.size());

        for (const int value : nums) {
            if (!seen.insert(value).second) {
                return true;
            }
        }

        return false;
    }
};
