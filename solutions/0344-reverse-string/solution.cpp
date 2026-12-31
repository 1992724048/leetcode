#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto reverseString(std::vector<char>& s) -> void {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::size_t left = 0;
        std::size_t right = s.size();
        while (left + 1 < right) {
            --right;
            std::swap(s[left], s[right]);
            ++left;
        }
    }
};
