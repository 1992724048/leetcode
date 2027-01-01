#include <bitset>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto gardenNoAdj(int n, std::vector<std::vector<int>>& paths) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        constexpr int kFlowerKinds = 4;
        const auto garden_count = static_cast<std::size_t>(n);

        std::vector<std::vector<int>> neighbors(garden_count);
        for (const std::vector<int>& path : paths) {
            const auto first = static_cast<std::size_t>(path[0] - 1);
            const auto second = static_cast<std::size_t>(path[1] - 1);
            neighbors[first].push_back(static_cast<int>(second));
            neighbors[second].push_back(static_cast<int>(first));
        }

        std::vector<int> planted(garden_count, 0);
        for (std::size_t garden = 0; garden < garden_count; ++garden) {
            std::bitset<kFlowerKinds + 1> used;
            for (const int neighbor : neighbors[garden]) {
                const int neighbor_flower = planted[static_cast<std::size_t>(neighbor)];
                if (neighbor_flower != 0) {
                    used.set(static_cast<std::size_t>(neighbor_flower));
                }
            }

            for (int flower = 1; flower <= kFlowerKinds; ++flower) {
                if (!used.test(static_cast<std::size_t>(flower))) {
                    planted[garden] = flower;
                    break;
                }
            }
        }

        return planted;
    }
};
