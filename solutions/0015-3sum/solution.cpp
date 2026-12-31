#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto threeSum(std::vector<int>& nums) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        std::vector<std::vector<int>> triplets;
        const std::size_t count = nums.size();

        for (std::size_t first = 0; first + 2 < count; ++first) {
            if (first > 0 && nums[first] == nums[first - 1]) {
                continue;
            }

            if (nums[first] + nums[first + 1] + nums[first + 2] > 0) {
                break;
            }

            if (nums[first] + nums[count - 2] + nums[count - 1] < 0) {
                continue;
            }

            std::size_t left = first + 1;
            std::size_t right = count - 1;
            while (left < right) {
                const int sum = nums[first] + nums[left] + nums[right];
                if (sum < 0) {
                    ++left;
                } else if (sum > 0) {
                    --right;
                } else {
                    triplets.push_back({nums[first], nums[left], nums[right]});

                    while (left < right && nums[left] == nums[left + 1]) {
                        ++left;
                    }

                    while (left < right && nums[right] == nums[right - 1]) {
                        --right;
                    }

                    ++left;
                    --right;
                }
            }
        }

        return triplets;
    }
};
