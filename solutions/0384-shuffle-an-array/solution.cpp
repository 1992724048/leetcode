#include <cstddef>
#include <random>
#include <utility>
#include <vector>

class Solution {
public:
    Solution(std::vector<int>& nums) : original_(nums) {}

    auto reset() -> std::vector<int> {
        return original_;
    }

    auto shuffle() -> std::vector<int> {
        std::vector<int> arrangement = original_;
        for (std::size_t remaining = arrangement.size(); remaining > 1; --remaining) {
            std::uniform_int_distribution<std::size_t> distribution(0, remaining - 1);
            std::swap(arrangement[remaining - 1], arrangement[distribution(generator_)]);
        }

        return arrangement;
    }

private:
    std::vector<int> original_;
    std::mt19937 generator_{std::random_device{}()};
};
