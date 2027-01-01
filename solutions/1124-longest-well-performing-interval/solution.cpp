#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto longestWPI(std::vector<int>& hours) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int tiring_hours = 8;
        const int day_count = static_cast<int>(hours.size());
        const int offset = day_count + 1;
        const std::size_t table_size = (static_cast<std::size_t>(day_count) * 2) + 3;
        std::vector<int> first_index(table_size, -1);
        first_index[static_cast<std::size_t>(offset)] = 0;

        int best = 0;
        int prefix = 0;
        for (int index = 0; index < day_count; ++index) {
            prefix += hours[static_cast<std::size_t>(index)] > tiring_hours ? 1 : -1;
            const int length = index + 1;
            if (prefix > 0) {
                best = std::max(best, length);
            } else {
                const int lookup_index = prefix - 1 + offset;
                const int earlier = first_index[static_cast<std::size_t>(lookup_index)];
                if (earlier != -1) {
                    best = std::max(best, length - earlier);
                }
            }

            const int prefix_index = prefix + offset;
            const auto slot = static_cast<std::size_t>(prefix_index);
            if (first_index[slot] == -1) {
                first_index[slot] = length;
            }
        }

        return best;
    }
};
