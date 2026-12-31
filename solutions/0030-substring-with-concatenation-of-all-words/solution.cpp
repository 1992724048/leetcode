#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findSubstring(std::string s, std::vector<std::string>& words) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        const std::size_t word_length = words.front().size();
        const std::size_t word_count = words.size();
        const std::size_t total_length = word_length * word_count;
        const std::size_t text_length = s.size();

        std::vector<int> starts;
        if (total_length > text_length) {
            return starts;
        }

        std::unordered_map<std::string, std::size_t> required;
        required.reserve(word_count * 2);
        for (const std::string& word : words) {
            ++required[word];
        }

        for (std::size_t offset = 0; offset < word_length && offset + total_length <= text_length; ++offset) {
            std::unordered_map<std::string, std::size_t> window;
            window.reserve(word_count * 2);

            std::size_t matched = 0;
            std::size_t left = offset;
            for (std::size_t right = offset; right + word_length <= text_length; right += word_length) {
                const std::string token = s.substr(right, word_length);
                const auto target = required.find(token);
                if (target == required.end()) {
                    window.clear();
                    matched = 0;
                    left = right + word_length;
                    continue;
                }

                const std::size_t needed = target->second;
                if (++window[token] == needed) {
                    ++matched;
                }

                while (window[token] > needed) {
                    const std::string left_token = s.substr(left, word_length);
                    if (window[left_token] == required[left_token]) {
                        --matched;
                    }

                    --window[left_token];
                    left += word_length;
                }

                if (matched == required.size()) {
                    starts.push_back(static_cast<int>(right + word_length - total_length));
                }
            }
        }

        return starts;
    }
};
