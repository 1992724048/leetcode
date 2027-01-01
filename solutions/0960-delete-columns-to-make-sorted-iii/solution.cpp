#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto minDeletionSize(std::vector<std::string>& strs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t column_count = strs[0].size();
        std::vector<int> longest_chain(column_count, 1);
        int best_length = 0;

        for (std::size_t current = 0; current < column_count; ++current) {
            for (std::size_t previous = 0; previous < current; ++previous) {
                bool compatible = true;
                for (const std::string& row : strs) {
                    if (row[previous] > row[current]) {
                        compatible = false;
                        break;
                    }
                }
                if (compatible) {
                    longest_chain[current] = std::max(longest_chain[current], longest_chain[previous] + 1);
                }
            }
            best_length = std::max(best_length, longest_chain[current]);
        }

        return static_cast<int>(column_count) - best_length;
    }
};
