#include <algorithm>
#include <cstddef>
#include <string>

class Solution {
public:
    auto orderlyQueue(std::string s, int k) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the by-value parameter and the short names
        if (k > 1) {
            std::ranges::sort(s);
            return s;
        }

        std::string best = s;
        for (std::size_t shift = 1; shift < s.size(); ++shift) {
            std::string rotated = s.substr(shift) + s.substr(0, shift);
            if (rotated < best) {
                best = std::move(rotated);
            }
        }

        return best;
    }
};
