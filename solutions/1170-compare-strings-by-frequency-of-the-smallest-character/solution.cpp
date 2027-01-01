#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;
constexpr char first_letter = 'a';

auto smallest_char_frequency(const std::string& text) -> int {
    std::array<int, alphabet_size> letter_counts{};
    for (const char letter : text) {
        ++letter_counts.at(static_cast<std::size_t>(letter - first_letter));
    }

    for (const int count : letter_counts) {
        if (count > 0) {
            return count;
        }
    }
    return 0;
}

}  // namespace

class Solution {
public:
    auto numSmallerByFrequency(std::vector<std::string>& queries, std::vector<std::string>& words) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::vector<int> word_frequencies;
        word_frequencies.reserve(words.size());
        for (const std::string& word : words) {
            word_frequencies.push_back(smallest_char_frequency(word));
        }
        std::ranges::sort(word_frequencies);

        std::vector<int> answers;
        answers.reserve(queries.size());
        for (const std::string& query : queries) {
            const int threshold = smallest_char_frequency(query);
            const auto larger_begin = std::ranges::upper_bound(word_frequencies, threshold);
            answers.push_back(static_cast<int>(word_frequencies.end() - larger_begin));
        }

        return answers;
    }
};
