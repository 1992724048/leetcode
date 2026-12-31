#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

void collect_subsets(const std::vector<int>& numbers, std::size_t start, std::vector<int>& current, std::vector<std::vector<int>>& subsets) {
    subsets.push_back(current);

    for (std::size_t index = start; index < numbers.size(); ++index) {
        if (index > start && numbers.at(index) == numbers.at(index - 1)) {
            continue;
        }

        current.push_back(numbers.at(index));
        collect_subsets(numbers, index + 1, current, subsets);
        current.pop_back();
    }
}

}  // namespace

class Solution {
public:
    auto subsetsWithDup(std::vector<int>& nums) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        std::vector<int> current;
        std::vector<std::vector<int>> subsets;
        collect_subsets(nums, 0, current, subsets);

        return subsets;
    }
};
