#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto numRollsToTarget(int n, int k, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the fixed parameter names and order
        constexpr int kMod = 1'000'000'007;
        if (target < n || target > n * k) {
            return 0;
        }

        const auto target_sum = static_cast<std::size_t>(target);
        const auto face_count = static_cast<std::size_t>(k);
        std::vector<int> ways(target_sum + 1, 0);
        std::vector<int> next_ways(target_sum + 1, 0);
        ways[0] = 1;

        for (int dice = 0; dice < n; ++dice) {
            std::ranges::fill(next_ways, 0);
            for (std::size_t sum = 0; sum <= target_sum; ++sum) {
                if (ways[sum] == 0) {
                    continue;
                }
                const std::size_t face_limit = std::min(face_count, target_sum - sum);
                for (std::size_t face = 1; face <= face_limit; ++face) {
                    int& slot = next_ways[sum + face];
                    slot += ways[sum];
                    if (slot >= kMod) {
                        slot -= kMod;
                    }
                }
            }
            std::swap(ways, next_ways);
        }

        return ways[target_sum];
    }
};
