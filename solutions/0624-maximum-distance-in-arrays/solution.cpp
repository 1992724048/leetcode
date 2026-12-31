#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxDistance(std::vector<std::vector<int>>& arrays) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int min_first = arrays.front().front();
        int max_last = arrays.front().back();
        int best = 0;

        for (std::size_t i = 1; i < arrays.size(); ++i) {
            const std::vector<int>& current = arrays[i];
            best = std::max({best, max_last - current.front(), current.back() - min_first});
            min_first = std::min(min_first, current.front());
            max_last = std::max(max_last, current.back());
        }

        return best;
    }
};
