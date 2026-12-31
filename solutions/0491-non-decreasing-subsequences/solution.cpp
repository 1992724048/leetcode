#include <cstddef>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto findSubsequences(std::vector<int>& nums) -> std::vector<std::vector<int>> {
        current_.clear();
        result_.clear();
        collect(nums, 0);

        return result_;
    }

private:
    void collect(const std::vector<int>& nums, std::size_t start) {
        constexpr std::size_t min_length = 2;

        if (current_.size() >= min_length) {
            result_.push_back(current_);
        }

        std::unordered_set<int> used_at_level;
        for (std::size_t index = start; index < nums.size(); ++index) {
            const int value = nums.at(index);
            if (!current_.empty() && value < current_.back()) {
                continue;
            }
            if (!used_at_level.insert(value).second) {
                continue;
            }

            current_.push_back(value);
            collect(nums, index + 1);
            current_.pop_back();
        }
    }

    std::vector<std::vector<int>> result_;
    std::vector<int> current_;
};
