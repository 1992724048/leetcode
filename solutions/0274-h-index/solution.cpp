#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

class Solution {
public:
    auto hIndex(std::vector<int>& citations) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::ranges::sort(citations, std::greater<>());

        std::size_t h_index = 0;
        while (h_index < citations.size() && std::cmp_greater(citations[h_index], h_index)) {
            ++h_index;
        }

        return static_cast<int>(h_index);
    }
};
