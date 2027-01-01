#include <algorithm>
#include <vector>

class Solution {
public:
    auto pancakeSort(std::vector<int>& arr) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> flips;
        for (int target_value = static_cast<int>(arr.size()); target_value >= 2; --target_value) {
            int position = 0;
            while (arr[position] != target_value) {
                ++position;
            }
            if (position == target_value - 1) {
                continue;
            }
            if (position > 0) {
                flips.push_back(position + 1);
                std::reverse(arr.begin(), arr.begin() + position + 1);
            }
            flips.push_back(target_value);
            std::reverse(arr.begin(), arr.begin() + target_value);
        }

        return flips;
    }
};
