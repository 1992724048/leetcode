#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto longestValidParentheses(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const auto length = static_cast<int>(text.size());
        std::vector<int> pending_open;
        pending_open.reserve(text.size() + 1);
        pending_open.push_back(-1);

        int best = 0;
        for (int index = 0; index < length; ++index) {
            if (text[static_cast<std::size_t>(index)] == '(') {
                pending_open.push_back(index);
                continue;
            }

            pending_open.pop_back();
            if (pending_open.empty()) {
                pending_open.push_back(index);
            } else {
                best = std::max(best, index - pending_open.back());
            }
        }

        return best;
    }
};
