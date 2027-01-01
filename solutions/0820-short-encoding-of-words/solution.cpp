#include <cstddef>
#include <string>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto minimumLengthEncoding(std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::unordered_set<std::string> unique_words(words.begin(), words.end());
        std::unordered_set<std::string> covered;
        for (const std::string& word : unique_words) {
            for (std::size_t start = 1; start < word.size(); ++start) {
                const std::string suffix = word.substr(start);
                if (unique_words.contains(suffix)) {
                    covered.insert(suffix);
                }
            }
        }

        int total_length = 0;
        for (const std::string& word : unique_words) {
            if (!covered.contains(word)) {
                total_length += static_cast<int>(word.size()) + 1;
            }
        }

        return total_length;
    }
};
