#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

auto lowest_set_bit(std::size_t value) -> std::size_t {
    return value & (~value + 1);
}

auto fenwick_add(std::vector<int>& tree, std::size_t index) -> void {
    for (std::size_t slot = index; slot < tree.size(); slot += lowest_set_bit(slot)) {
        tree[slot] += 1;
    }
}

auto fenwick_prefix_sum(const std::vector<int>& tree, std::size_t count) -> int {
    int total = 0;
    for (std::size_t slot = count; slot > 0; slot -= lowest_set_bit(slot)) {
        total += tree[slot];
    }
    return total;
}

}  // namespace

class Solution {
public:
    auto countSmaller(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::vector<int> sorted_values = nums;
        std::ranges::sort(sorted_values);
        sorted_values.erase(std::ranges::unique(sorted_values).begin(), sorted_values.end());

        std::vector<int> tree(sorted_values.size() + 1, 0);
        std::vector<int> smaller_counts(count, 0);
        for (std::size_t offset = 0; offset < count; ++offset) {
            const std::size_t index = count - 1 - offset;
            const auto found = std::ranges::lower_bound(sorted_values, nums[index]);
            const std::size_t rank = static_cast<std::size_t>(found - sorted_values.begin());
            smaller_counts[index] = fenwick_prefix_sum(tree, rank);
            fenwick_add(tree, rank + 1);
        }

        return smaller_counts;
    }
};
