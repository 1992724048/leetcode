#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto movesToMakeZigzag(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best_cost = std::numeric_limits<int>::max();

        // valley_parity 0 lowers the even indices into valleys, 1 lowers the odd indices.
        for (int valley_parity = 0; valley_parity < 2; ++valley_parity) {
            int cost = 0;
            for (auto index = static_cast<std::size_t>(valley_parity); index < nums.size(); index += 2) {
                int neighbour_limit = std::numeric_limits<int>::max();
                if (index > 0) {
                    neighbour_limit = std::min(neighbour_limit, nums[index - 1]);
                }
                if (index + 1 < nums.size()) {
                    neighbour_limit = std::min(neighbour_limit, nums[index + 1]);
                }
                const int value = nums[index];
                if (value >= neighbour_limit) {
                    cost += value - neighbour_limit + 1;
                }
            }
            best_cost = std::min(best_cost, cost);
        }

        return best_cost;
    }
};
