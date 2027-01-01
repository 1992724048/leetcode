#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto buddyStrings(std::string first, std::string second) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template fixes the by-value parameters
        if (first.size() != second.size()) {
            return false;
        }

        constexpr std::size_t kAlphabetSize = 26;
        constexpr int kLetterBase = 'a';
        std::vector<int> frequency(kAlphabetSize, 0);
        std::size_t first_mismatch = 0;
        std::size_t second_mismatch = 0;
        std::size_t mismatch_count = 0;
        for (std::size_t index = 0; index < first.size(); ++index) {
            ++frequency.at(static_cast<std::size_t>(first[index] - kLetterBase));
            if (first[index] == second[index]) {
                continue;
            }
            if (mismatch_count == 0) {
                first_mismatch = index;
            } else if (mismatch_count == 1) {
                second_mismatch = index;
            } else {
                return false;
            }
            ++mismatch_count;
        }

        if (mismatch_count == 2) {
            return first[first_mismatch] == second[second_mismatch] && first[second_mismatch] == second[first_mismatch];
        }
        if (mismatch_count == 1) {
            return false;
        }

        return std::ranges::any_of(frequency, [](const int count) -> bool {
            return count > 1;
        });
    }
};
