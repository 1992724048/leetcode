#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto mergeStones(std::vector<int>& stones, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const std::size_t stone_count = stones.size();
        const auto group_size = static_cast<std::size_t>(k);
        if (group_size > 1 && (stone_count - 1) % (group_size - 1) != 0) {
            return -1;
        }

        std::vector<int> prefix(stone_count + 1, 0);
        for (std::size_t index = 0; index < stone_count; ++index) {
            prefix[index + 1] = prefix[index] + stones[index];
        }

        const int unreachable_cost = std::numeric_limits<int>::max() / 2;
        std::vector<std::vector<std::vector<int>>> cost(
            stone_count,
            std::vector<std::vector<int>>(stone_count, std::vector<int>(group_size + 1, unreachable_cost)));
        for (std::size_t index = 0; index < stone_count; ++index) {
            cost[index][index][1] = 0;
        }

        for (std::size_t length = 2; length <= stone_count; ++length) {
            for (std::size_t left = 0; left + length <= stone_count; ++left) {
                const std::size_t right = left + length - 1;
                const std::size_t max_groups = std::min(group_size, length);
                for (std::size_t groups = 2; groups <= max_groups; ++groups) {
                    for (std::size_t split = left; split < right; ++split) {
                        const int left_cost = cost[left][split][1];
                        const int right_cost = cost[split + 1][right][groups - 1];
                        if (left_cost == unreachable_cost || right_cost == unreachable_cost) {
                            continue;
                        }
                        cost[left][right][groups] = std::min(cost[left][right][groups], left_cost + right_cost);
                    }
                }

                if (cost[left][right][group_size] != unreachable_cost) {
                    cost[left][right][1] = cost[left][right][group_size] + prefix[right + 1] - prefix[left];
                }
            }
        }

        return cost[0][stone_count - 1][1];
    }
};
