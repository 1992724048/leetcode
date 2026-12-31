#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findPairs(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter,readability-identifier-length): LeetCode template requires a non-static member function with parameter name k
        std::unordered_map<int, int> frequencies;
        frequencies.reserve((nums.size() * 2) + 1);
        for (const int value : nums) {
            ++frequencies[value];
        }

        int pairs = 0;
        if (k == 0) {
            for (const auto& entry : frequencies) {
                if (entry.second >= 2) {
                    ++pairs;
                }
            }
            return pairs;
        }

        for (const auto& entry : frequencies) {
            if (frequencies.contains(entry.first + k)) {
                ++pairs;
            }
        }

        return pairs;
    }
};
