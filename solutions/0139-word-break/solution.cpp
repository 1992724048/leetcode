#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto wordBreak(std::string text, std::vector<std::string>& word_dict) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-non-const-parameter): LeetCode template requires a non-static member function with these parameter types
        const std::unordered_set<std::string> words(word_dict.begin(), word_dict.end());

        std::size_t max_word_length = 0;
        for (const std::string& word : word_dict) {
            max_word_length = std::max(max_word_length, word.size());
        }

        std::vector<bool> reachable(text.size() + 1, false);
        reachable.at(0) = true;

        for (std::size_t end = 1; end <= text.size(); ++end) {
            const std::size_t min_start = (end > max_word_length) ? (end - max_word_length) : 0;
            for (std::size_t start = min_start; start < end; ++start) {
                if (reachable.at(start) && words.contains(text.substr(start, end - start))) {
                    reachable.at(end) = true;
                    break;
                }
            }
        }

        return reachable.at(text.size());
    }
};
