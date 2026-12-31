#include <algorithm>
#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto makesquare(std::vector<int>& matchsticks) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int total_length = std::accumulate(matchsticks.begin(), matchsticks.end(), 0);
        if (total_length % 4 != 0) {
            return false;
        }

        const int side_length = total_length / 4;
        if (side_length <= 0) {
            return false;
        }

        const int count = static_cast<int>(matchsticks.size());
        const int full_mask = (1 << count) - 1;
        std::vector<int> remainder(std::size_t{1} << static_cast<unsigned int>(count), -1);
        remainder[0] = 0;

        for (int mask = 0; mask <= full_mask; ++mask) {
            if (remainder[mask] < 0) {
                continue;
            }

            for (int index = 0; index < count; ++index) {
                const int bit = 1 << index;
                if ((mask & bit) != 0) {
                    continue;
                }

                const int used = remainder[mask] + matchsticks[index];
                if (used > side_length) {
                    continue;
                }

                const int next_mask = mask | bit;
                remainder[next_mask] = std::max(remainder[next_mask], used % side_length);
            }
        }

        return remainder[full_mask] == 0;
    }
};
