#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

namespace {

constexpr std::size_t alphabet_size = 26;

auto longest_valid_substring(const std::string& text, int min_frequency, std::size_t left, std::size_t right) -> int {
    if (right - left < static_cast<std::size_t>(min_frequency)) {
        return 0;
    }

    std::array<int, alphabet_size> frequencies{};
    for (std::size_t index = left; index < right; ++index) {
        ++frequencies.at(static_cast<std::size_t>(text.at(index) - 'a'));
    }

    int best = 0;
    std::size_t segment_start = left;
    bool has_invalid = false;
    for (std::size_t index = left; index < right; ++index) {
        if (frequencies.at(static_cast<std::size_t>(text.at(index) - 'a')) < min_frequency) {
            has_invalid = true;
            best = std::max(best, longest_valid_substring(text, min_frequency, segment_start, index));
            segment_start = index + 1;
        }
    }

    if (!has_invalid) {
        return static_cast<int>(right - left);
    }

    return std::max(best, longest_valid_substring(text, min_frequency, segment_start, right));
}

}  // namespace

class Solution {
public:
    auto longestSubstring(std::string s, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with parameters named s and k
        if (k <= 1) {
            return static_cast<int>(s.size());
        }

        return longest_valid_substring(s, k, 0, s.size());
    }
};
