#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto uncommonFromSentences(std::string s1, std::string s2) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature, by-value parameters and names s1/s2
        std::unordered_map<std::string, int> word_counts;
        const auto count_words = [&word_counts](const std::string& sentence) -> void {
            std::istringstream stream(sentence);
            std::string word;
            while (stream >> word) {
                ++word_counts[word];
            }
        };

        count_words(s1);
        count_words(s2);

        std::vector<std::string> uncommon;
        for (const auto& [word, count] : word_counts) {
            if (count == 1) {
                uncommon.push_back(word);
            }
        }

        return uncommon;
    }
};
