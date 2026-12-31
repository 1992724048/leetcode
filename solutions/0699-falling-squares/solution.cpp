#include <algorithm>
#include <vector>

class Solution {
public:
    auto fallingSquares(std::vector<std::vector<int>>& positions) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(positions.size());
        std::vector<int> tops(count, 0);
        std::vector<int> tallest_after_drop;
        tallest_after_drop.reserve(count);
        int tallest = 0;

        for (int index = 0; index < count; ++index) {
            const int left = positions[index][0];
            const int side = positions[index][1];
            const int right = left + side;
            int base = 0;

            for (int previous = 0; previous < index; ++previous) {
                const int other_left = positions[previous][0];
                const int other_right = other_left + positions[previous][1];
                if (other_left < right && left < other_right) {
                    base = std::max(base, tops[previous]);
                }
            }

            tops[index] = base + side;
            tallest = std::max(tallest, tops[index]);
            tallest_after_drop.push_back(tallest);
        }

        return tallest_after_drop;
    }
};
