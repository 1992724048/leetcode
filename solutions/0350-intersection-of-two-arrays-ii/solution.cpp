#include <unordered_map>
#include <vector>

class Solution {
public:
    auto intersect(std::vector<int>& nums1, std::vector<int>& nums2) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::unordered_map<int, int> remaining;
        remaining.reserve(nums1.size());
        for (const int value : nums1) {
            ++remaining[value];
        }

        std::vector<int> result;
        for (const int value : nums2) {
            const auto match = remaining.find(value);
            if (match != remaining.end() && match->second > 0) {
                result.push_back(value);
                --match->second;
            }
        }

        return result;
    }
};
