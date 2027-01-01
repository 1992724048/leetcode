#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto diStringMatch(std::string s) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes a non-static member function whose by-value parameter is named s
        int low_value = 0;
        int high_value = static_cast<int>(s.size());
        std::vector<int> permutation;
        permutation.reserve(s.size() + 1);

        for (const char pattern : s) {
            if (pattern == 'I') {
                permutation.push_back(low_value);
                ++low_value;
            } else {
                permutation.push_back(high_value);
                --high_value;
            }
        }

        permutation.push_back(low_value);
        return permutation;
    }
};
