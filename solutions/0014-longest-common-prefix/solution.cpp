#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto longestCommonPrefix(std::vector<std::string>& strs) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::string& anchor = strs.front();
        std::size_t prefix_length = anchor.size();

        for (std::size_t index = 1; index < strs.size() && prefix_length > 0; ++index) {
            const std::string& candidate = strs[index];
            const std::size_t limit = std::min(prefix_length, candidate.size());
            std::size_t matched = 0;
            while (matched < limit && candidate[matched] == anchor[matched]) {
                ++matched;
            }

            prefix_length = matched;
        }

        return anchor.substr(0, prefix_length);
    }
};
