#include <unordered_set>
#include <vector>

class Solution {
public:
    auto intersection(std::vector<int>& nums1, std::vector<int>& nums2) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const std::unordered_set<int> first_values(nums1.begin(), nums1.end());
        std::unordered_set<int> collected;
        std::vector<int> result;
        for (const int value : nums2) {
            if (first_values.contains(value) && collected.insert(value).second) {
                result.push_back(value);
            }
        }

        return result;
    }
};
