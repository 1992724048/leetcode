#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_set>
#include <vector>

namespace {
void collect_sentences(const std::string& text, std::size_t position, const std::unordered_set<std::string>& words, const std::vector<bool>& can_finish, std::size_t max_word_length, std::string& current, std::vector<std::string>& sentences) {
    if (position == text.size()) {
        sentences.push_back(current);
        return;
    }

    for (std::size_t length = 1; length <= max_word_length && position + length <= text.size(); ++length) {
        const std::string word = text.substr(position, length);
        if (!words.contains(word) || !can_finish.at(position + length)) {
            continue;
        }

        const std::size_t saved_size = current.size();
        if (!current.empty()) {
            current += ' ';
        }
        current += word;

        collect_sentences(text, position + length, words, can_finish, max_word_length, current, sentences);

        current.resize(saved_size);
    }
}
}  // namespace

class Solution {
public:
    auto wordBreak(std::string text, std::vector<std::string>& word_dict) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-non-const-parameter): LeetCode template requires a non-static member function with these parameter types
        const std::unordered_set<std::string> words(word_dict.begin(), word_dict.end());

        std::size_t max_word_length = 0;
        for (const std::string& word : word_dict) {
            max_word_length = std::max(max_word_length, word.size());
        }

        std::vector<bool> can_finish(text.size() + 1, false);
        can_finish.at(text.size()) = true;

        for (std::size_t remaining = text.size(); remaining > 0; --remaining) {
            const std::size_t start = remaining - 1;
            const std::size_t longest = std::min(max_word_length, text.size() - start);
            for (std::size_t length = 1; length <= longest; ++length) {
                if (can_finish.at(start + length) && words.contains(text.substr(start, length))) {
                    can_finish.at(start) = true;
                    break;
                }
            }
        }

        std::vector<std::string> sentences;
        std::string current;
        collect_sentences(text, 0, words, can_finish, max_word_length, current, sentences);

        return sentences;
    }
};
