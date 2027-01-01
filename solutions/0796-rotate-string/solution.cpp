#include <string>

class Solution {
public:
    auto rotateString(std::string s, std::string goal) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameters and parameter name s
        if (s.size() != goal.size()) {
            return false;
        }

        const std::string doubled = s + s;
        return doubled.find(goal) != std::string::npos;  // NOLINT(readability-container-contains): std::string::contains is C++23 while the MSVC gate builds with /std:c++20
    }
};
