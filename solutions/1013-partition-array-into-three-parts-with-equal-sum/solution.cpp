#include <numeric>
#include <vector>

class Solution {
public:
    auto canThreePartsEqualSum(std::vector<int>& arr) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int kPartCount = 3;
        const int total = std::accumulate(arr.begin(), arr.end(), 0);
        if (total % kPartCount != 0) {
            return false;
        }

        const int target = total / kPartCount;
        int completed_parts = 0;
        int running_sum = 0;

        for (const int value : arr) {
            running_sum += value;
            if (running_sum == target) {
                ++completed_parts;
                running_sum = 0;
            }
        }

        return completed_parts >= kPartCount;
    }
};
