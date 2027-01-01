#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto largeGroupPositions(std::string s) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name s
        constexpr std::size_t min_group_size = 3;
        const std::size_t length = s.size();
        std::vector<std::vector<int>> groups;

        std::size_t start = 0;
        while (start < length) {
            std::size_t end = start;
            while (end + 1 < length && s[end + 1] == s[start]) {
                ++end;
            }
            if (end - start + 1 >= min_group_size) {
                groups.push_back({static_cast<int>(start), static_cast<int>(end)});
            }
            start = end + 1;
        }

        return groups;
    }
};
