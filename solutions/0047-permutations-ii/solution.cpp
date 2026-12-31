#include <algorithm>
#include <vector>

class Solution {
public:
    auto permuteUnique(std::vector<int>& nums) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        std::vector<std::vector<int>> permutations;
        permutations.push_back(nums);

        while (std::ranges::next_permutation(nums).found) {
            permutations.push_back(nums);
        }

        return permutations;
    }
};
