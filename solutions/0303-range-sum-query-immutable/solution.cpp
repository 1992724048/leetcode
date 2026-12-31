#include <cstddef>
#include <vector>

class NumArray {
public:
    explicit NumArray(std::vector<int>& nums) : prefix_(nums.size() + 1, 0) {
        for (std::size_t index = 0; index < nums.size(); ++index) {
            prefix_[index + 1] = prefix_[index] + nums[index];
        }
    }

    auto sumRange(int left, int right) -> int {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the range parameter order
        const auto end = static_cast<std::size_t>(right) + 1;
        const auto start = static_cast<std::size_t>(left);
        return static_cast<int>(prefix_[end] - prefix_[start]);
    }

private:
    std::vector<long long> prefix_;
};
