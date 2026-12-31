#include <algorithm>
#include <cstdint>
#include <random>
#include <vector>

class Solution {
public:
    explicit Solution(std::vector<int>& weights)  // NOLINT(readability-non-const-parameter): LeetCode template fixes the constructor parameter type
        : generator_(std::random_device{}()) {
        prefix_sums_.reserve(weights.size());
        std::int64_t running_sum = 0;
        for (const int weight : weights) {
            running_sum += weight;
            prefix_sums_.push_back(running_sum);
        }
    }

    auto pickIndex() -> int {
        std::uniform_int_distribution<std::int64_t> distribution(0, prefix_sums_.back() - 1);
        const std::int64_t target = distribution(generator_);
        const auto found = std::ranges::upper_bound(prefix_sums_, target);
        return static_cast<int>(found - prefix_sums_.begin());
    }

private:
    std::mt19937_64 generator_;
    std::vector<std::int64_t> prefix_sums_;
};
