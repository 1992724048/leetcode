#include <cstddef>
#include <vector>

class NumArray {
public:
    explicit NumArray(std::vector<int>& nums) : values_(nums), tree_(nums.size() + 1, 0) {
        for (std::size_t index = 0; index < values_.size(); ++index) {
            add_delta(index, values_[index]);
        }
    }

    auto update(int index, int val) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the update parameter order
        const auto position = static_cast<std::size_t>(index);
        const int delta = val - values_[position];
        values_[position] = val;
        add_delta(position, delta);
    }

    auto sumRange(int left, int right) -> int {
        const long long range_sum = prefix_sum(static_cast<std::size_t>(right) + 1)
            - prefix_sum(static_cast<std::size_t>(left));
        return static_cast<int>(range_sum);
    }

private:
    static auto lowest_set_bit(std::size_t value) -> std::size_t {
        return value & (~value + 1);
    }

    auto add_delta(std::size_t position, int delta) -> void {  // NOLINT(bugprone-easily-swappable-parameters): position selects the Fenwick slot and delta is its increment
        for (std::size_t slot = position + 1; slot < tree_.size(); slot += lowest_set_bit(slot)) {
            tree_[slot] += delta;
        }
    }

    [[nodiscard]] auto prefix_sum(std::size_t count) const -> long long {
        long long total = 0;
        for (std::size_t slot = count; slot > 0; slot -= lowest_set_bit(slot)) {
            total += tree_[slot];
        }
        return total;
    }

    std::vector<int> values_;
    std::vector<long long> tree_;
};
