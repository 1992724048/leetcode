#include <cstddef>
#include <vector>

class Solution {
public:
    auto moveZeroes(std::vector<int>& nums) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t write_index = 0;

        for (std::size_t read_index = 0; read_index < nums.size(); ++read_index) {
            if (nums[read_index] == 0) {
                continue;
            }

            if (write_index != read_index) {
                nums[write_index] = nums[read_index];
                nums[read_index] = 0;
            }

            ++write_index;
        }
    }
};
