#include <algorithm>
#include <string>

class Solution {
public:
    auto findLUSlength(std::string first, std::string second) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with two by-value string parameters in order
        if (first == second) {
            return -1;
        }

        return static_cast<int>(std::max(first.size(), second.size()));
    }
};
