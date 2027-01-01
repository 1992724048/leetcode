#include <cstddef>
#include <set>
#include <vector>

class Solution {
public:
    auto advantageCount(std::vector<int>& nums1, std::vector<int>& nums2) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::multiset<int> remaining(nums1.begin(), nums1.end());
        std::vector<int> assigned;
        assigned.reserve(nums2.size());

        for (const int threshold : nums2) {
            auto chosen = remaining.upper_bound(threshold);
            if (chosen == remaining.end()) {
                chosen = remaining.begin();
            }
            assigned.push_back(*chosen);
            remaining.erase(chosen);
        }

        return assigned;
    }
};
