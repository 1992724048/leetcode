#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

auto count_letters(const std::string& word) -> std::vector<int> {
    std::vector<int> counts(alphabet_size, 0);
    for (const char letter : word) {
        ++counts[static_cast<std::size_t>(letter - 'a')];
    }
    return counts;
}

}  // namespace

class Solution {
public:
    auto wordSubsets(std::vector<std::string>& words1, std::vector<std::string>& words2) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> required(alphabet_size, 0);
        for (const std::string& word : words2) {
            const auto counts = count_letters(word);
            for (std::size_t letter = 0; letter < alphabet_size; ++letter) {
                required[letter] = std::max(required[letter], counts[letter]);
            }
        }

        std::vector<std::string> result;
        result.reserve(words1.size());
        for (const std::string& word : words1) {
            const auto counts = count_letters(word);
            bool contains_all = true;
            for (std::size_t letter = 0; letter < alphabet_size; ++letter) {
                if (counts[letter] < required[letter]) {
                    contains_all = false;
                    break;
                }
            }
            if (contains_all) {
                result.push_back(word);
            }
        }

        return result;
    }
};
