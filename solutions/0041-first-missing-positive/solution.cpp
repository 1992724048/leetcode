#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto firstMissingPositive(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto count = static_cast<int>(nums.size());

        for (int index = 0; index < count; ++index) {
            while (true) {
                const auto position = static_cast<std::size_t>(index);
                const int value = nums.at(position);
                if (value < 1 || value > count) {
                    break;
                }

                const auto target_position = static_cast<std::size_t>(value - 1);
                if (nums.at(target_position) == value) {
                    break;
                }

                std::swap(nums.at(position), nums.at(target_position));
            }
        }

        for (int index = 0; index < count; ++index) {
            if (nums.at(static_cast<std::size_t>(index)) != index + 1) {
                return index + 1;
            }
        }

        return count + 1;
    }
};
