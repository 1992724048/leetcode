#include <vector>

class Solution {
public:
    auto singleNumber(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int single = 0;

        for (const int value : nums) {
            single ^= value;
        }

        return single;
    }
};
