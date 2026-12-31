#include <cstddef>
#include <vector>

class Solution {
public:
    auto majorityElement(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int candidate_first = 0;
        int candidate_second = 0;
        int balance_first = 0;
        int balance_second = 0;

        for (const int value : nums) {
            if (balance_first > 0 && value == candidate_first) {
                ++balance_first;
            } else if (balance_second > 0 && value == candidate_second) {
                ++balance_second;
            } else if (balance_first == 0) {
                candidate_first = value;
                balance_first = 1;
            } else if (balance_second == 0) {
                candidate_second = value;
                balance_second = 1;
            } else {
                --balance_first;
                --balance_second;
            }
        }

        const int threshold = static_cast<int>(nums.size() / 3);
        int occurrences_first = 0;
        int occurrences_second = 0;
        for (const int value : nums) {
            if (value == candidate_first) {
                ++occurrences_first;
            } else if (value == candidate_second) {
                ++occurrences_second;
            }
        }

        std::vector<int> result;
        if (occurrences_first > threshold) {
            result.push_back(candidate_first);
        }

        if (occurrences_second > threshold && candidate_second != candidate_first) {
            result.push_back(candidate_second);
        }

        return result;
    }
};
