#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

class Solution {
public:
    auto toGoatLatin(std::string sentence) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::string result;
        result.reserve(sentence.size() + sentence.size());

        std::size_t start = 0;
        int word_index = 1;
        while (start < sentence.size()) {
            std::size_t end = sentence.find(' ', start);
            if (end == std::string::npos) {
                end = sentence.size();
            }

            const std::string_view word = std::string_view(sentence).substr(start, end - start);
            if (is_vowel(word.front())) {
                result.append(word.data(), word.size());
            } else {
                result.append(word.data() + 1, word.size() - 1);
                result.push_back(word.front());
            }
            result.append("ma");
            result.append(static_cast<std::size_t>(word_index), 'a');

            if (end < sentence.size()) {
                result.push_back(' ');
            }
            start = end + 1;
            ++word_index;
        }

        return result;
    }

private:
    static auto is_vowel(char letter) -> bool {
        constexpr std::string_view vowels = "aeiouAEIOU";
        return std::ranges::any_of(vowels, [letter](char vowel) -> bool { return vowel == letter; });
    }
};
