#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace {

auto can_split_into_words(std::string_view word, const std::unordered_set<std::string_view>& dictionary) -> bool {
    const std::size_t length = word.size();
    std::vector<int> pieces(length + 1, -1);
    pieces[0] = 0;

    for (std::size_t end = 1; end <= length; ++end) {
        for (std::size_t begin = 0; begin < end; ++begin) {
            if (pieces[begin] < 0) {
                continue;
            }
            if (!dictionary.contains(word.substr(begin, end - begin))) {
                continue;
            }

            pieces[end] = std::max(pieces[end], pieces[begin] + 1);
        }
    }

    return pieces[length] >= 2;
}

}  // namespace

class Solution {
public:
    auto findAllConcatenatedWordsInADict(std::vector<std::string>& words) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<std::string_view> dictionary;
        dictionary.reserve(words.size());
        for (const std::string& word : words) {
            dictionary.insert(word);
        }

        std::vector<std::string> concatenated;
        for (const std::string& word : words) {
            if (can_split_into_words(word, dictionary)) {
                concatenated.push_back(word);
            }
        }

        return concatenated;
    }
};
