#include <cstddef>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto mostCommonWord(std::string paragraph, std::vector<std::string>& banned) -> std::string {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const std::unordered_set<std::string> banned_words(banned.begin(), banned.end());
        std::unordered_map<std::string, int> counts;
        std::string best_word;
        int best_count = 0;

        paragraph.push_back(' ');
        std::string current;
        for (const char letter : paragraph) {
            if (letter >= 'A' && letter <= 'Z') {
                current.push_back(static_cast<char>(letter - 'A' + 'a'));
            } else if (letter >= 'a' && letter <= 'z') {
                current.push_back(letter);
            } else if (!current.empty()) {
                if (!banned_words.contains(current)) {
                    const int count = ++counts[current];
                    if (count > best_count) {
                        best_count = count;
                        best_word = current;
                    }
                }
                current.clear();
            }
        }

        return best_word;
    }
};
