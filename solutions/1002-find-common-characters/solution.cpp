#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto commonChars(std::vector<std::string>& words) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int kLetterCount = 26;
        std::vector<int> minimum_counts(static_cast<std::size_t>(kLetterCount), 0);

        for (const char letter : words.front()) {
            ++minimum_counts[static_cast<std::size_t>(letter - 'a')];
        }

        for (std::size_t word_index = 1; word_index < words.size(); ++word_index) {
            std::vector<int> current_counts(static_cast<std::size_t>(kLetterCount), 0);
            for (const char letter : words[word_index]) {
                ++current_counts[static_cast<std::size_t>(letter - 'a')];
            }

            for (std::size_t letter = 0; letter < static_cast<std::size_t>(kLetterCount); ++letter) {
                minimum_counts[letter] = std::min(minimum_counts[letter], current_counts[letter]);
            }
        }

        std::vector<std::string> result;
        for (std::size_t letter = 0; letter < static_cast<std::size_t>(kLetterCount); ++letter) {
            const std::string single(1, static_cast<char>('a' + static_cast<int>(letter)));
            for (int repeat = 0; repeat < minimum_counts[letter]; ++repeat) {
                result.push_back(single);
            }
        }

        return result;
    }
};
