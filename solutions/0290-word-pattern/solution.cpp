#include <sstream>
#include <string>
#include <unordered_map>

class Solution {
public:
    auto wordPattern(std::string pattern, std::string s) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        std::istringstream stream(s);
        std::unordered_map<char, std::string> pattern_to_word;
        std::unordered_map<std::string, char> word_to_pattern;

        for (const char symbol : pattern) {
            std::string word;
            if (!(stream >> word)) {
                return false;
            }

            const auto pattern_match = pattern_to_word.find(symbol);
            const auto word_match = word_to_pattern.find(word);
            if (pattern_match == pattern_to_word.end() && word_match == word_to_pattern.end()) {
                pattern_to_word.emplace(symbol, word);
                word_to_pattern.emplace(word, symbol);
                continue;
            }

            if (pattern_match == pattern_to_word.end() || word_match == word_to_pattern.end()) {
                return false;
            }

            if (pattern_match->second != word || word_match->second != symbol) {
                return false;
            }
        }

        std::string leftover;
        return !(stream >> leftover);
    }
};
