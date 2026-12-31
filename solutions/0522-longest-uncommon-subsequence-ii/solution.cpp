#include <cstddef>
#include <string>
#include <utility>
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
    auto findLUSlength(std::vector<std::string>& strs) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        int longest = -1;
        for (std::size_t i = 0; i < strs.size(); ++i) {
            const std::string& candidate = strs.at(i);
            if (std::cmp_less_equal(candidate.size(), longest)) {
                continue;
            }

            bool shared = false;
            for (std::size_t j = 0; j < strs.size(); ++j) {
                if (i != j && is_subsequence(candidate, strs.at(j))) {
                    shared = true;
                    break;
                }
            }
            if (!shared) {
                longest = static_cast<int>(candidate.size());
            }
        }

        return longest;
    }
};
