#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto replaceWords(std::vector<std::string>& dictionary, std::string sentence) -> std::string {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static): LeetCode template fixes the by-value sentence parameter and non-static member function
        std::unordered_set<std::string> roots(dictionary.begin(), dictionary.end());
        std::size_t max_root_length = 0;
        for (const std::string& root : dictionary) {
            max_root_length = std::max(max_root_length, root.size());
        }

        const std::size_t length = sentence.size();
        std::string result;
        result.reserve(length);

        std::size_t position = 0;
        while (position < length) {
            std::size_t word_end = sentence.find(' ', position);
            if (word_end == std::string::npos) {
                word_end = length;
            }

            const std::size_t word_length = word_end - position;
            const std::size_t limit = std::min(max_root_length, word_length);
            std::size_t replacement_length = word_length;
            for (std::size_t prefix_length = 1; prefix_length <= limit; ++prefix_length) {
                if (roots.contains(sentence.substr(position, prefix_length))) {
                    replacement_length = prefix_length;
                    break;
                }
            }

            if (!result.empty()) {
                result.push_back(' ');
            }
            result.append(sentence, position, replacement_length);

            position = word_end + 1;
        }

        return result;
    }
};
