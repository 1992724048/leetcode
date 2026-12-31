#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr int alphabet_size = 26;
constexpr std::int8_t memo_unknown = -1;
constexpr std::int8_t memo_false = 0;
constexpr std::int8_t memo_true = 1;

auto has_same_letters(std::string_view first, std::string_view second) -> bool {
    std::array<int, alphabet_size> counts{};
    for (std::size_t index = 0; index < first.size(); ++index) {
        const char first_char = first.at(index);
        const char second_char = second.at(index);
        counts.at(static_cast<std::size_t>(first_char - 'a')) += 1;
        counts.at(static_cast<std::size_t>(second_char - 'a')) -= 1;
    }

    return std::ranges::all_of(counts, [](int count) -> bool { return count == 0; });
}

struct MatchRange {
    int first_start;
    int second_start;
    int length;
};

class ScrambleMatcher {
public:
    ScrambleMatcher(std::string_view first, std::string_view second)
        : first_(first),
          second_(second),
          length_(static_cast<int>(first.size())),
          memo_(memo_size(length_), memo_unknown) {}

    auto matches(const MatchRange& range) -> bool {
        const auto first_begin = static_cast<std::size_t>(range.first_start);
        const auto second_begin = static_cast<std::size_t>(range.second_start);
        const auto span = static_cast<std::size_t>(range.length);
        const auto size = static_cast<std::size_t>(length_);
        const std::size_t first_offset = (span * size) + first_begin;
        const std::size_t memo_index = (first_offset * size) + second_begin;
        if (memo_.at(memo_index) != memo_unknown) {
            return memo_.at(memo_index) == memo_true;
        }

        const std::string_view first_slice = first_.substr(first_begin, span);
        const std::string_view second_slice = second_.substr(second_begin, span);
        if (first_slice == second_slice) {
            return remember(memo_index, true);
        }

        if (!has_same_letters(first_slice, second_slice)) {
            return remember(memo_index, false);
        }

        for (int split = 1; split < range.length; ++split) {
            const int remaining = range.length - split;
            const MatchRange first_prefix{.first_start = range.first_start, .second_start = range.second_start, .length = split};
            const MatchRange first_suffix{.first_start = range.first_start + split, .second_start = range.second_start + split, .length = remaining};
            const bool keep_order = matches(first_prefix) && matches(first_suffix);

            const MatchRange swapped_prefix{.first_start = range.first_start, .second_start = range.second_start + remaining, .length = split};
            const MatchRange swapped_suffix{.first_start = range.first_start + split, .second_start = range.second_start, .length = remaining};
            const bool swap_order = matches(swapped_prefix) && matches(swapped_suffix);
            if (keep_order || swap_order) {
                return remember(memo_index, true);
            }
        }

        return remember(memo_index, false);
    }

private:
    [[nodiscard]] static auto memo_size(int length) -> std::size_t {
        const auto size = static_cast<std::size_t>(length);
        return size * size * (size + 1);
    }

    auto remember(std::size_t memo_index, bool value) -> bool {
        memo_.at(memo_index) = value ? memo_true : memo_false;
        return value;
    }

    std::string_view first_;
    std::string_view second_;
    int length_;
    std::vector<std::int8_t> memo_;
};

}  // namespace

class Solution {
public:
    auto isScramble(std::string s1, std::string s2) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        if (s1.size() != s2.size()) {
            return false;
        }

        if (s1.empty()) {
            return true;
        }

        ScrambleMatcher matcher(s1, s2);
        return matcher.matches(MatchRange{.first_start = 0, .second_start = 0, .length = static_cast<int>(s1.size())});
    }
};
