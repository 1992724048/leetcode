#include <algorithm>
#include <vector>

class Solution {
public:
    auto minEatingSpeed(std::vector<int>& piles, int h) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto finishable = [&piles, h](int speed) -> bool {
            long long spent = 0;
            for (const int pile : piles) {
                spent += (static_cast<long long>(pile) + speed - 1) / speed;
                if (spent > h) {
                    return false;
                }
            }

            return true;
        };

        int low = 1;
        int high = *std::ranges::max_element(piles);
        while (low < high) {
            const int middle = low + ((high - low) / 2);
            if (finishable(middle)) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return low;
    }
};
