#include <cstdint>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto fourSumCount(std::vector<int>& nums1, std::vector<int>& nums2, std::vector<int>& nums3, std::vector<int>& nums4) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with four positional arrays
        std::unordered_map<int, int> pair_sums;
        pair_sums.reserve(nums1.size() * nums2.size() * 2);

        for (const int first : nums1) {
            for (const int second : nums2) {
                ++pair_sums[first + second];
            }
        }

        std::int64_t total = 0;
        for (const int third : nums3) {
            for (const int fourth : nums4) {
                const auto found = pair_sums.find(-(third + fourth));
                if (found != pair_sums.end()) {
                    total += found->second;
                }
            }
        }

        return static_cast<int>(total);
    }
};
