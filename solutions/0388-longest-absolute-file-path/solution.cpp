#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

auto contains_dot(std::string_view text) -> bool {
    return text.find('.') != std::string_view::npos;
}

}  // namespace

class Solution {
public:
    auto lengthLongestPath(std::string input) -> int {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static): LeetCode template fixes the by-value parameter and non-static member signature
        std::vector<int> level_lengths;
        int longest = 0;

        std::size_t line_begin = 0;
        while (line_begin < input.size()) {
            const std::size_t newline = input.find('\n', line_begin);
            const std::size_t line_end = newline == std::string::npos ? input.size() : newline;
            const std::string_view line(input.data() + line_begin, line_end - line_begin);

            std::size_t depth = 0;
            while (depth < line.size() && line[depth] == '\t') {
                ++depth;
            }

            const std::string_view name = line.substr(depth);
            const int parent_length = depth == 0 ? 0 : level_lengths[depth - 1] + 1;
            const int current_length = parent_length + static_cast<int>(name.size());
            if (level_lengths.size() <= depth) {
                level_lengths.resize(depth + 1, 0);
            }

            level_lengths[depth] = current_length;
            if (contains_dot(name)) {
                longest = std::max(longest, current_length);
            }

            line_begin = line_end + 1;
        }

        return longest;
    }
};
