#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxCoins(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        const std::size_t total = count + 2;

        std::vector<int> values(total, 1);
        for (std::size_t index = 0; index < count; ++index) {
            values[index + 1] = nums[index];
        }

        const std::size_t table_size = total * total;
        std::vector<int> storage(2 * table_size, 0);
        int* const forward = storage.data();
        int* const transposed = storage.data() + table_size;

        for (std::size_t span = 2; span < total; ++span) {
            for (std::size_t left = 0; left + span < total; ++left) {
                const std::size_t right = left + span;
                const int boundary_product = values[left] * values[right];
                const int* const forward_row = forward + (left * total);
                const int* const transposed_row = transposed + (right * total);
                const int* const value_row = values.data();

                int best = 0;
                for (std::size_t last = left + 1; last < right; ++last) {
                    const int candidate = forward_row[last] + transposed_row[last]
                        + (boundary_product * value_row[last]);
                    best = std::max(best, candidate);
                }

                forward[(left * total) + right] = best;
                transposed[(right * total) + left] = best;
            }
        }

        return forward[total - 1];
    }
};
