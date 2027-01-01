#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto xorGame(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::uint32_t total_xor = 0;
        for (const int value : nums) {
            total_xor ^= static_cast<std::uint32_t>(value);
        }

        return total_xor == 0 || nums.size() % 2 == 0;
    }
};
