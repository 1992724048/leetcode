#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto shortestToChar(std::string s, char c) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter names s/c
        const std::size_t length = s.size();
        std::vector<int> answer(length, 0);

        int last = -static_cast<int>(length) * 2;
        for (std::size_t index = 0; index < length; ++index) {
            if (s[index] == c) {
                last = static_cast<int>(index);
            }
            answer[index] = static_cast<int>(index) - last;
        }

        last = static_cast<int>(length) * 3;
        for (std::size_t offset = 0; offset < length; ++offset) {
            const std::size_t index = length - 1 - offset;
            if (s[index] == c) {
                last = static_cast<int>(index);
            }
            answer[index] = std::min(answer[index], last - static_cast<int>(index));
        }

        return answer;
    }
};
