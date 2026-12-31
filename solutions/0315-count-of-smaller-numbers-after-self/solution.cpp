#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

constexpr long long direct_span_limit = 65536;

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

auto count_smaller_compressed(const std::vector<int>& nums) -> std::vector<int> {
    const std::size_t count = nums.size();
    std::vector<int> sorted_values = nums;
    std::ranges::sort(sorted_values);
    sorted_values.erase(std::ranges::unique(sorted_values).begin(), sorted_values.end());

    std::vector<int> tree(sorted_values.size() + 1, 0);
    std::vector<int> smaller_counts(count, 0);
    for (std::size_t offset = 0; offset < count; ++offset) {
        const std::size_t index = count - 1 - offset;
        const auto found = std::ranges::lower_bound(sorted_values, nums[index]);
        const auto rank = static_cast<std::size_t>(found - sorted_values.begin());
        smaller_counts[index] = fenwick_prefix_sum(tree, rank);
        fenwick_add(tree, rank + 1);
    }

    return smaller_counts;
}

}  // namespace

class Solution {
public:
    auto countSmaller(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.empty()) {
            return {};
        }

        const auto [min_it, max_it] = std::ranges::minmax_element(nums);
        const int min_value = *min_it;
        const auto span = static_cast<long long>(*max_it) - static_cast<long long>(min_value);
        if (span >= direct_span_limit) {
            return count_smaller_compressed(nums);
        }

        const auto tree_size = static_cast<std::size_t>(span) + 2;
        std::vector<int> tree(tree_size, 0);
        std::vector<int> smaller_counts(nums.size(), 0);
        int* const tree_ptr = tree.data();

        for (std::size_t index = nums.size(); index-- > 0;) {
            const auto rank = static_cast<std::size_t>(nums[index] - min_value);
            int total = 0;
            for (std::size_t slot = rank; slot > 0; slot &= slot - 1) {
                total += tree_ptr[slot];
            }
            smaller_counts[index] = total;
            for (std::size_t slot = rank + 1; slot < tree_size; slot += lowest_set_bit(slot)) {
                tree_ptr[slot] += 1;
            }
        }

        return smaller_counts;
    }
};
