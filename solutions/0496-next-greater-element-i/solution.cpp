#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto nextGreaterElement(std::vector<int>& nums1, std::vector<int>& nums2) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template fixes the signature
        std::unordered_map<int, int> next_greater;
        std::vector<int> pending;

        for (const int value : nums2) {
            while (!pending.empty() && pending.back() < value) {
                next_greater[pending.back()] = value;
                pending.pop_back();
            }

            pending.push_back(value);
        }

        std::vector<int> answer;
        answer.reserve(nums1.size());
        for (const int value : nums1) {
            const auto found = next_greater.find(value);
            answer.push_back(found != next_greater.end() ? found->second : -1);
        }

        return answer;
    }
};
