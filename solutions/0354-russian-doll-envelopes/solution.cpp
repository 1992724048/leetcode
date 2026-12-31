#include <algorithm>
#include <vector>

class Solution {
public:
    auto maxEnvelopes(std::vector<std::vector<int>>& envelopes) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(envelopes, [](const std::vector<int>& first, const std::vector<int>& second) -> bool {
            if (first[0] != second[0]) {
                return first[0] < second[0];
            }

            return first[1] > second[1];
        });

        std::vector<int> tails;
        for (const auto& envelope : envelopes) {
            const int height = envelope[1];
            const auto slot = std::ranges::lower_bound(tails, height);
            if (slot == tails.end()) {
                tails.push_back(height);
            } else {
                *slot = height;
            }
        }

        return static_cast<int>(tails.size());
    }
};
