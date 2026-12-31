#include <cstddef>
#include <vector>

class Solution {
public:
    auto findNumberOfLIS(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t length = nums.size();
        std::vector<int> lengths(length, 1);
        std::vector<int> counts(length, 1);
        int best_length = 0;
        int total = 0;

        for (std::size_t index = 0; index < length; ++index) {
            for (std::size_t previous = 0; previous < index; ++previous) {
                if (nums[previous] >= nums[index]) {
                    continue;
                }

                const int candidate = lengths[previous] + 1;
                if (candidate > lengths[index]) {
                    lengths[index] = candidate;
                    counts[index] = counts[previous];
                } else if (candidate == lengths[index]) {
                    counts[index] += counts[previous];
                }
            }

            if (lengths[index] > best_length) {
                best_length = lengths[index];
                total = counts[index];
            } else if (lengths[index] == best_length) {
                total += counts[index];
            }
        }

        return total;
    }
};
