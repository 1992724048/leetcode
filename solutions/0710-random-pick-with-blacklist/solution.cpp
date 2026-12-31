#include <random>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Solution {
public:
    Solution(int n, std::vector<int>& blacklist)  // NOLINT(readability-identifier-length): LeetCode template fixes the parameter name n
        : valid_count_(n - static_cast<int>(blacklist.size())) {
        const std::unordered_set<int> blocked(blacklist.begin(), blacklist.end());
        int candidate = valid_count_;

        for (const int value : blacklist) {
            if (value >= valid_count_) {
                continue;
            }

            while (blocked.contains(candidate)) {
                ++candidate;
            }
            remap_[value] = candidate;
            ++candidate;
        }
    }

    auto pick() -> int {
        std::uniform_int_distribution<int> distribution(0, valid_count_ - 1);
        const int raw = distribution(generator_);
        const auto match = remap_.find(raw);
        if (match != remap_.end()) {
            return match->second;
        }

        return raw;
    }

private:
    int valid_count_;
    std::unordered_map<int, int> remap_;
    std::mt19937 generator_{std::random_device{}()};
};
