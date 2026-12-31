#include <cstddef>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    Solution(std::vector<int>& nums) {  // NOLINT(readability-non-const-parameter): LeetCode template fixes the constructor parameter type
        for (std::size_t index = 0; index < nums.size(); ++index) {
            positions_[nums.at(index)].push_back(static_cast<int>(index));
        }
    }

    auto pick(int target) -> int {
        const auto found = positions_.find(target);
        if (found == positions_.end()) {
            return -1;
        }

        const auto& candidates = found->second;
        std::uniform_int_distribution<std::size_t> distribution(0, candidates.size() - 1);
        return candidates.at(distribution(random_engine_));
    }

private:
    std::unordered_map<int, std::vector<int>> positions_;
    std::mt19937 random_engine_{std::random_device{}()};
};
