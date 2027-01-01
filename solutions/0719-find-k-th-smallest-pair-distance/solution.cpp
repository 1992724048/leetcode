#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

auto count_pairs_within(const std::vector<int>& sorted_values, int max_distance) -> long long {
    long long pair_count = 0;
    std::size_t window_start = 0;
    for (std::size_t window_end = 0; window_end < sorted_values.size(); ++window_end) {
        while (sorted_values[window_end] - sorted_values[window_start] > max_distance) {
            ++window_start;
        }

        pair_count += static_cast<long long>(window_end - window_start);
    }

    return pair_count;
}

}  // namespace

class Solution {
public:
    auto smallestDistancePair(std::vector<int>& nums, int kth) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);
        int low = 0;
        int high = nums.back() - nums.front();
        while (low < high) {
            const int middle = low + ((high - low) / 2);
            if (count_pairs_within(nums, middle) >= kth) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return low;
    }
};
