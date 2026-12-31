#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
public:
    auto maxProduct(std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr char first_letter = 'a';
        const std::size_t word_count = words.size();
        std::vector<std::uint32_t> letter_masks(word_count, 0);
        for (std::size_t index = 0; index < word_count; ++index) {
            std::uint32_t mask = 0;
            for (const char letter : words[index]) {
                mask |= static_cast<std::uint32_t>(1) << static_cast<unsigned int>(letter - first_letter);
            }
            letter_masks[index] = mask;
        }

        int best = 0;
        for (std::size_t first = 0; first < word_count; ++first) {
            for (std::size_t second = first + 1; second < word_count; ++second) {
                if ((letter_masks[first] & letter_masks[second]) != 0) {
                    continue;
                }
                const int product = static_cast<int>(words[first].size() * words[second].size());
                best = std::max(best, product);
            }
        }

        return best;
    }
};
