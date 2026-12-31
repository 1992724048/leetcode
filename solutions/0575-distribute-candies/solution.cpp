#include <algorithm>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto distributeCandies(std::vector<int>& candy_type) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::unordered_set<int> unique_types(candy_type.begin(), candy_type.end());
        const auto half_count = static_cast<int>(candy_type.size() / 2);

        return std::min(half_count, static_cast<int>(unique_types.size()));
    }
};
