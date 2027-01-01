#include <algorithm>
#include <cstddef>
#include <deque>
#include <vector>

class Solution {
public:
    auto shortestSubarray(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::vector<long long> prefix(count + 1, 0);
        for (std::size_t index = 0; index < count; ++index) {
            prefix[index + 1] = prefix[index] + nums[index];
        }

        std::deque<std::size_t> candidates;
        std::size_t best = count + 1;
        for (std::size_t index = 0; index <= count; ++index) {
            while (!candidates.empty() && prefix[index] - prefix[candidates.front()] >= target) {
                best = std::min(best, index - candidates.front());
                candidates.pop_front();
            }
            while (!candidates.empty() && prefix[candidates.back()] >= prefix[index]) {
                candidates.pop_back();
            }
            candidates.push_back(index);
        }

        return best <= count ? static_cast<int>(best) : -1;
    }
};
