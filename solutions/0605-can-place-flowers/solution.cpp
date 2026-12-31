#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto canPlaceFlowers(std::vector<int>& flowerbed, int needed) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t available = 0;

        for (std::size_t i = 0; i < flowerbed.size(); ++i) {
            if (flowerbed.at(i) != 0) {
                continue;
            }

            const bool left_empty = (i == 0) || (flowerbed.at(i - 1) == 0);
            const bool right_empty = (i + 1 == flowerbed.size()) || (flowerbed.at(i + 1) == 0);
            if (left_empty && right_empty) {
                flowerbed.at(i) = 1;
                ++available;
            }
        }

        return std::cmp_greater_equal(available, needed);
    }
};
