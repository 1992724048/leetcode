#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct WordFrequency {
    std::string word;
    int count;
};

}  // namespace

class Solution {
public:
    auto topKFrequent(std::vector<std::string>& words, int top_count) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::string, int> frequencies;
        frequencies.reserve(words.size());
        for (const std::string& word : words) {
            ++frequencies[word];
        }

        std::vector<WordFrequency> entries;
        entries.reserve(frequencies.size());
        for (const auto& [word, count] : frequencies) {
            entries.push_back(WordFrequency{.word = word, .count = count});
        }

        std::ranges::sort(entries, [](const WordFrequency& left, const WordFrequency& right) -> bool {
            if (left.count != right.count) {
                return left.count > right.count;
            }
            return left.word < right.word;
        });

        std::vector<std::string> result;
        const auto result_count = static_cast<std::size_t>(top_count);
        result.reserve(result_count);
        for (std::size_t index = 0; index < result_count; ++index) {
            result.push_back(entries[index].word);
        }

        return result;
    }
};
