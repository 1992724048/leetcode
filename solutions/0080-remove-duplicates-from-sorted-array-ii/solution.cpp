#include <cstddef>
#include <vector>

class Solution {
public:
    auto removeDuplicates(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t max_occurrences = 2;

        std::size_t write_index = 0;
        for (std::size_t read_index = 0; read_index < nums.size(); ++read_index) {
            if (write_index < max_occurrences || nums[read_index] != nums[write_index - max_occurrences]) {
                nums[write_index] = nums[read_index];
                ++write_index;
            }
        }

        return static_cast<int>(write_index);
    }
};
