#include <cstddef>
#include <string>
#include <vector>

namespace {

auto is_subsequence(const std::string& candidate, const std::string& source) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): candidate is matched against source in a fixed, non-commutative order
    std::size_t matched = 0;
    for (const char letter : source) {
        if (matched < candidate.size() && candidate[matched] == letter) {
            ++matched;
        }
    }

    return matched == candidate.size();
}

}  // namespace

class Solution {
public:
    auto findLongestWord(std::string source, std::vector<std::string>& dictionary) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-non-const-parameter): LeetCode template requires a non-static member function with a by-value string and a mutable vector reference
        std::string best;
        for (const std::string& word : dictionary) {
            if (word.size() < best.size()) {
                continue;
            }
            if (word.size() == best.size() && word >= best) {
                continue;
            }
            if (is_subsequence(word, source)) {
                best = word;
            }
        }

        return best;
    }
};
