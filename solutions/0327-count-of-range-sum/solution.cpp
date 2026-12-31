#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

class FenwickTree {
public:
    explicit FenwickTree(const std::size_t size) : tree_(size + 1, 0) {}

    void add(const std::size_t index) {
        for (std::size_t i = index + 1; i < tree_.size(); i += i & (~i + 1)) {
            ++tree_[i];
        }
    }

    [[nodiscard]] auto prefix_sum(const std::size_t count) const -> int {
        int total = 0;
        for (std::size_t i = count; i > 0; i -= i & (~i + 1)) {
            total += tree_[i];
        }

        return total;
    }

private:
    std::vector<int> tree_;
};

}  // namespace

class Solution {
public:
    auto countRangeSum(std::vector<int>& nums, int lower, int upper) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const std::size_t size = nums.size();
        std::vector<std::int64_t> prefix_sums(size + 1, 0);
        for (std::size_t i = 0; i < size; ++i) {
            prefix_sums[i + 1] = prefix_sums[i] + static_cast<std::int64_t>(nums[i]);
        }

        std::vector<std::int64_t> coordinates = prefix_sums;
        std::ranges::sort(coordinates);
        coordinates.erase(std::ranges::unique(coordinates).begin(), coordinates.end());

        FenwickTree tree(coordinates.size());
        const auto insert = [&](const std::int64_t value) -> void {
            const auto position = static_cast<std::size_t>(
                std::ranges::lower_bound(coordinates, value) - coordinates.begin());
            tree.add(position);
        };
        const auto count_le = [&](const std::int64_t value) -> int {
            const auto count = static_cast<std::size_t>(
                std::ranges::upper_bound(coordinates, value) - coordinates.begin());
            return tree.prefix_sum(count);
        };
        const auto count_lt = [&](const std::int64_t value) -> int {
            const auto count = static_cast<std::size_t>(
                std::ranges::lower_bound(coordinates, value) - coordinates.begin());
            return tree.prefix_sum(count);
        };

        const std::int64_t low = lower;
        const std::int64_t high = upper;
        std::int64_t answer = 0;

        insert(prefix_sums[0]);
        for (std::size_t i = 1; i <= size; ++i) {
            answer += static_cast<std::int64_t>(count_le(prefix_sums[i] - low))
                - static_cast<std::int64_t>(count_lt(prefix_sums[i] - high));
            insert(prefix_sums[i]);
        }

        return static_cast<int>(answer);
    }
};
