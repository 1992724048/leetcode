#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto longestWord(std::vector<std::string>& words) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::unordered_set<std::string> dictionary(words.begin(), words.end());
        std::vector<std::string> ordered(words.begin(), words.end());
        std::ranges::sort(ordered);

        std::string best;
        for (const std::string& word : ordered) {
            if (word.size() <= best.size()) {
                continue;
            }

            bool buildable = true;
            for (std::size_t prefix_length = 1; prefix_length < word.size(); ++prefix_length) {
                if (!dictionary.contains(word.substr(0, prefix_length))) {
                    buildable = false;
                    break;
                }
            }

            if (buildable) {
                best = word;
            }
        }

        return best;
    }
};
