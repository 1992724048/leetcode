#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto findContentChildren(std::vector<int>& greed, std::vector<int>& cookies) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the (greed, cookies) parameter order
        std::ranges::sort(greed);
        std::ranges::sort(cookies);

        std::size_t content = 0;
        for (std::size_t index = 0; index < cookies.size() && content < greed.size(); ++index) {
            if (cookies.at(index) >= greed.at(content)) {
                ++content;
            }
        }

        return static_cast<int>(content);
    }
};
