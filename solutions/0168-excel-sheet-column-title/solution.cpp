#include <algorithm>
#include <string>

class Solution {
public:
    auto convertToTitle(int columnNumber) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int alphabet_size = 26;
        std::string title;
        int remaining = columnNumber;

        while (remaining > 0) {
            --remaining;
            title.push_back(static_cast<char>('A' + (remaining % alphabet_size)));
            remaining /= alphabet_size;
        }

        std::ranges::reverse(title);
        return title;
    }
};
