#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxSumAfterPartitioning(std::vector<int>& arr, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const auto max_length = static_cast<std::size_t>(k);
        std::vector<int> best(arr.size() + 1, 0);

        for (std::size_t end = 1; end <= arr.size(); ++end) {
            int group_max = 0;
            int group_best = 0;
            for (std::size_t length = 1; length <= max_length && length <= end; ++length) {
                group_max = std::max(group_max, arr[end - length]);
                const int candidate = best[end - length] + (static_cast<int>(length) * group_max);
                group_best = std::max(group_best, candidate);
            }
            best[end] = group_best;
        }

        return best[arr.size()];
    }
};
