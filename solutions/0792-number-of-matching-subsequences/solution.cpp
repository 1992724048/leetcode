#include <array>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto numMatchingSubseq(std::string s, std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name s
        constexpr std::size_t alphabet_size = 26;

        const auto length = static_cast<int>(s.size());
        std::vector<std::array<int, alphabet_size>> next_position(static_cast<std::size_t>(length) + 1);
        next_position.at(static_cast<std::size_t>(length)).fill(length);
        for (int index = length - 1; index >= 0; --index) {
            const auto slot = static_cast<std::size_t>(index);
            next_position.at(slot) = next_position.at(slot + 1);
            next_position.at(slot).at(static_cast<std::size_t>(s.at(slot) - 'a')) = index;
        }

        int matched = 0;
        for (const std::string& word : words) {
            int position = 0;
            bool is_subsequence = true;
            for (const char letter : word) {
                const int found = next_position.at(static_cast<std::size_t>(position)).at(static_cast<std::size_t>(letter - 'a'));
                if (found == length) {
                    is_subsequence = false;
                    break;
                }
                position = found + 1;
            }
            if (is_subsequence) {
                ++matched;
            }
        }

        return matched;
    }
};
