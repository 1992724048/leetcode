#include <cstddef>
#include <string>

class Solution {
public:
    auto isSubsequence(std::string s, std::string t) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters named s and t in this order
        std::size_t matched = 0;

        for (const char letter : t) {
            if (matched < s.size() && s.at(matched) == letter) {
                ++matched;
            }
        }

        return matched == s.size();
    }
};
