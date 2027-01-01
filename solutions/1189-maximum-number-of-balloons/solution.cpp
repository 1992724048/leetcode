#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto maxNumberOfBalloons(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name
        constexpr char first_letter = 'a';
        constexpr std::size_t alphabet_size = 26;
        constexpr int repeated_letter_count = 2;

        std::array<int, alphabet_size> letter_counts{};
        for (const char letter : text) {
            ++letter_counts.at(static_cast<std::size_t>(letter - first_letter));
        }

        const int b_count = letter_counts.at(static_cast<std::size_t>('b' - first_letter));
        const int a_count = letter_counts.at(static_cast<std::size_t>('a' - first_letter));
        const int l_count = letter_counts.at(static_cast<std::size_t>('l' - first_letter)) / repeated_letter_count;
        const int o_count = letter_counts.at(static_cast<std::size_t>('o' - first_letter)) / repeated_letter_count;
        const int n_count = letter_counts.at(static_cast<std::size_t>('n' - first_letter));

        return std::min({b_count, a_count, l_count, o_count, n_count});
    }
};
