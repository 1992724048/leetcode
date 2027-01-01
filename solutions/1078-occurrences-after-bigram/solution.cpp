#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto findOcurrences(std::string text, std::string first, std::string second) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::vector<std::string> words;
        std::size_t word_start = 0;
        while (word_start <= text.size()) {
            const std::size_t space = text.find(' ', word_start);
            if (space == std::string::npos) {
                words.push_back(text.substr(word_start));
                break;
            }
            words.push_back(text.substr(word_start, space - word_start));
            word_start = space + 1;
        }

        std::vector<std::string> thirds;
        for (std::size_t index = 2; index < words.size(); ++index) {
            if (words[index - 2] == first && words[index - 1] == second) {
                thirds.push_back(words[index]);
            }
        }

        return thirds;
    }
};
