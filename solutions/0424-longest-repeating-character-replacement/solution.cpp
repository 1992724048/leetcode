#include <algorithm>
#include <cstddef>
#include <string>

class Solution {
public:
    auto characterReplacement(std::string text, int budget) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        int best = 0;

        for (char target = 'A'; target <= 'Z'; ++target) {
            std::size_t left = 0;
            int foreign_count = 0;

            for (std::size_t right = 0; right < text.size(); ++right) {
                if (text.at(right) != target) {
                    ++foreign_count;
                }

                while (foreign_count > budget) {
                    if (text.at(left) != target) {
                        --foreign_count;
                    }
                    ++left;
                }

                best = std::max(best, static_cast<int>(right - left + 1));
            }
        }

        return best;
    }
};
