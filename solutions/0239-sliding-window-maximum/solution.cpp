#include <cstddef>
#include <deque>
#include <vector>

class Solution {
public:
    auto maxSlidingWindow(std::vector<int>& nums, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        const auto window_size = static_cast<std::size_t>(k);
        std::deque<std::size_t> maxima_indices;
        std::vector<int> result;
        result.reserve(nums.size() - window_size + 1);

        for (std::size_t index = 0; index < nums.size(); ++index) {
            while (!maxima_indices.empty() && maxima_indices.front() + window_size <= index) {
                maxima_indices.pop_front();
            }

            while (!maxima_indices.empty() && nums[maxima_indices.back()] <= nums[index]) {
                maxima_indices.pop_back();
            }

            maxima_indices.push_back(index);

            if (index + 1 >= window_size) {
                result.push_back(nums[maxima_indices.front()]);
            }
        }

        return result;
    }
};
