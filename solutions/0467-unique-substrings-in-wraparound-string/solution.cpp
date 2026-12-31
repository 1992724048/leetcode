#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

namespace {

constexpr int alphabet_size = 26;

auto is_wraparound_successor(char previous, char current) -> bool {
    const int difference = current - previous;
    return (difference + alphabet_size) % alphabet_size == 1;
}

}  // namespace

class Solution {
public:
    auto findSubstringInWraproundString(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member function with a by-value string parameter
        std::array<int, static_cast<std::size_t>(alphabet_size)> longest_by_ending{};
        int run_length = 0;

        for (std::size_t index = 0; index < text.size(); ++index) {
            if (index > 0 && is_wraparound_successor(text[index - 1], text[index])) {
                ++run_length;
            } else {
                run_length = 1;
            }

            const auto letter = static_cast<std::size_t>(text[index] - 'a');
            longest_by_ending.at(letter) = std::max(longest_by_ending.at(letter), run_length);
        }

        int total = 0;
        for (const int length : longest_by_ending) {
            total += length;
        }

        return total;
    }
};
