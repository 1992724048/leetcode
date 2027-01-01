#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findAndReplacePattern(std::vector<std::string>& words, std::string pattern) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature, by-value pattern parameter and parameter order
        const auto canonical_form = [](const std::string& word) -> std::vector<int> {
            std::vector<int> shape;
            shape.reserve(word.size());
            std::unordered_map<char, int> first_seen;
            for (const char letter : word) {
                const auto insertion = first_seen.emplace(letter, static_cast<int>(first_seen.size()));
                shape.push_back(insertion.first->second);
            }
            return shape;
        };

        const std::vector<int> pattern_shape = canonical_form(pattern);
        std::vector<std::string> matches;
        for (const std::string& word : words) {
            if (word.size() == pattern.size() && canonical_form(word) == pattern_shape) {
                matches.push_back(word);
            }
        }

        return matches;
    }
};
