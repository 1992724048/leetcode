#include <cstddef>
#include <string>

class Solution {
public:
    auto countSubstrings(std::string s) -> int {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the by-value parameter, non-static member function and parameter name s
        const int length = static_cast<int>(s.size());
        int total = 0;
        for (int center = 0; center < length; ++center) {
            total += count_around(s, center, center);
            total += count_around(s, center, center + 1);
        }

        return total;
    }

private:
    static auto count_around(const std::string& text, int left, int right) -> int {  // NOLINT(bugprone-easily-swappable-parameters): left and right are the two expanding bounds of the same palindrome center
        const int length = static_cast<int>(text.size());
        int count = 0;
        while (left >= 0 && right < length && text[static_cast<std::size_t>(left)] == text[static_cast<std::size_t>(right)]) {
            ++count;
            --left;
            ++right;
        }

        return count;
    }
};
