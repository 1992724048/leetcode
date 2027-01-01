#include <array>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto countCharacters(std::vector<std::string>& words, std::string chars) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t kAlphabetSize = 26;
        std::array<int, kAlphabetSize> available{};
        for (const char letter : chars) {
            ++available.at(static_cast<std::size_t>(letter - 'a'));
        }

        int total_length = 0;
        for (const std::string& word : words) {
            std::array<int, kAlphabetSize> needed{};
            for (const char letter : word) {
                ++needed.at(static_cast<std::size_t>(letter - 'a'));
            }

            bool formable = true;
            for (std::size_t letter_index = 0; letter_index < kAlphabetSize; ++letter_index) {
                if (needed.at(letter_index) > available.at(letter_index)) {
                    formable = false;
                    break;
                }
            }
            if (formable) {
                total_length += static_cast<int>(word.size());
            }
        }

        return total_length;
    }
};
