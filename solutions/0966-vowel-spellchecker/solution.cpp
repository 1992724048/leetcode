#include <cctype>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

auto to_lowercase(std::string text) -> std::string {
    for (char& letter : text) {
        letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
    }
    return text;
}

auto vowel_pattern(const std::string& lowercase_word) -> std::string {
    std::string pattern = lowercase_word;
    for (char& letter : pattern) {
        if (letter == 'a' || letter == 'e' || letter == 'i' || letter == 'o' || letter == 'u') {
            letter = '*';
        }
    }
    return pattern;
}

}  // namespace

class Solution {
public:
    auto spellchecker(std::vector<std::string>& wordlist, std::vector<std::string>& queries) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<std::string> exact_words;
        std::unordered_map<std::string, std::string> lowercase_words;
        std::unordered_map<std::string, std::string> vowel_words;
        exact_words.reserve(wordlist.size());
        lowercase_words.reserve(wordlist.size());
        vowel_words.reserve(wordlist.size());

        for (const std::string& word : wordlist) {
            exact_words.insert(word);
            const std::string lowercase = to_lowercase(word);
            lowercase_words.emplace(lowercase, word);
            vowel_words.emplace(vowel_pattern(lowercase), word);
        }

        std::vector<std::string> answers;
        answers.reserve(queries.size());
        for (const std::string& query : queries) {
            if (exact_words.contains(query)) {
                answers.push_back(query);
                continue;
            }
            const std::string lowercase = to_lowercase(query);
            const auto lowercase_match = lowercase_words.find(lowercase);
            if (lowercase_match != lowercase_words.end()) {
                answers.push_back(lowercase_match->second);
                continue;
            }
            const auto vowel_match = vowel_words.find(vowel_pattern(lowercase));
            if (vowel_match != vowel_words.end()) {
                answers.push_back(vowel_match->second);
                continue;
            }
            answers.emplace_back();
        }

        return answers;
    }
};
