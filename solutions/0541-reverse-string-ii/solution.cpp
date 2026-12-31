#include <algorithm>
#include <cstddef>
#include <string>

namespace {

constexpr std::size_t reverse_group_factor = 2;

}  // namespace

class Solution {
public:
    auto reverseStr(std::string s, int k) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,performance-unnecessary-value-param): LeetCode template fixes the non-static signature, the parameter names, and the by-value string parameter
        const std::size_t size = s.size();
        const auto group = static_cast<std::size_t>(k);

        for (std::size_t start = 0; start < size; start += reverse_group_factor * group) {
            const std::size_t end = std::min(start + group, size);
            const auto first = s.begin() + static_cast<std::ptrdiff_t>(start);
            const auto last = s.begin() + static_cast<std::ptrdiff_t>(end);
            std::reverse(first, last);
        }

        return s;
    }
};
