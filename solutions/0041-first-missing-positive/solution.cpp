#include <cstddef>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto firstMissingPositive(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(nums.size());
        int* const data = nums.data();
        const int sentinel = count + 1;

        for (int index = 0; index < count; ++index) {
            const int value = data[index];
            const bool in_range = value >= 1 && value <= count;
            data[index] = in_range ? value : sentinel;
        }

        for (int index = 0; index < count; ++index) {
            const int value = std::abs(data[index]);
            if (value <= count) {
                data[value - 1] = -std::abs(data[value - 1]);
            }
        }

        for (int index = 0; index < count; ++index) {
            if (data[index] > 0) {
                return index + 1;
            }
        }

        return sentinel;
    }
};
