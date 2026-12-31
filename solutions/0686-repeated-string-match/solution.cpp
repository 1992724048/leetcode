#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

auto is_substring(const std::string_view text, const std::string_view pattern) -> bool {
    const std::size_t pattern_length = pattern.size();
    if (pattern_length == 0) {
        return true;
    }
    if (pattern_length > text.size()) {
        return false;
    }

    std::vector<std::size_t> prefix(pattern_length, 0);
    for (std::size_t index = 1; index < pattern_length; ++index) {
        std::size_t matched = prefix[index - 1];
        while (matched > 0 && pattern[index] != pattern[matched]) {
            matched = prefix[matched - 1];
        }
        if (pattern[index] == pattern[matched]) {
            ++matched;
        }
        prefix[index] = matched;
    }

    std::size_t matched = 0;
    for (const char letter : text) {
        while (matched > 0 && letter != pattern[matched]) {
            matched = prefix[matched - 1];
        }
        if (letter == pattern[matched]) {
            ++matched;
        }
        if (matched == pattern_length) {
            return true;
        }
    }

    return false;
}

}  // namespace

class Solution {
public:
    auto repeatedStringMatch(std::string base, std::string pattern) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters
        const std::size_t repeat_count = (pattern.size() + base.size() - 1) / base.size();
        std::string repeated;
        repeated.reserve(base.size() * (repeat_count + 1));
        for (std::size_t index = 0; index < repeat_count; ++index) {
            repeated += base;
        }

        if (is_substring(repeated, pattern)) {
            return static_cast<int>(repeat_count);
        }

        repeated += base;
        if (is_substring(repeated, pattern)) {
            return static_cast<int>(repeat_count + 1);
        }

        return -1;
    }
};
